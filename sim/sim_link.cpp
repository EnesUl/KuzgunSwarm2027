// sim/sim_link.cpp
//
// NE YAPAR
//   Ağ sorunlarını taklit eder.
//
// NASIL YAPAR
//   Paket kaybı (%20 testi), gecikme, YKİ bağlantısını kesme ve İHA düşmesi senaryoları.
//   Gönderilen paket her alıcı için ayrı kurayla kaybolur ya da gecikmeyle alıcının kuyruğuna
//   girer; poll() ağ saatine göre zamanı gelenleri teslim eder. Teslim sırasında gönderilen
//   paketler aynı poll()'da teslim edilmez, sonsuz döngü olmaz.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: sim/sim_link.hpp
//   Kullandığı:
//     - common/messages.hpp

#include "sim/sim_link.hpp"

#include <algorithm>

#include "common/messages.hpp"

namespace kuzgun {

// ---------------------------------------------------------------------------------------------
// SimLink
// ---------------------------------------------------------------------------------------------

SimLink::SimLink(SimNetwork* network) : network_(network) {}

SimLink::~SimLink() {
    if (network_ != nullptr) network_->detach(this);
}

bool SimLink::send(const Bytes& packet) {
    if (network_ == nullptr) return false;
    if (!enabled_ || packet.size() > kMaxPacketSize) {
        ++network_->stats_.rejected;
        return false;
    }
    network_->broadcast(this, packet);
    return true;
}

void SimLink::setReceiveHandler(ReceiveHandler handler) { handler_ = std::move(handler); }

int SimLink::poll() {
    if (network_ == nullptr) return 0;
    if (!enabled_) {
        network_->stats_.dropped += inbox_.size();
        inbox_.clear();
        return 0;
    }

    // Önce zamanı gelenleri ayır; handler'ın bu sırada gönderdikleri bir sonraki poll()'a kalır.
    std::vector<Bytes> due;
    const double now = network_->time();
    while (!inbox_.empty() && inbox_.begin()->first.first <= now) {
        due.push_back(std::move(inbox_.begin()->second));
        inbox_.erase(inbox_.begin());
    }

    for (const Bytes& packet : due) {
        if (network_ == nullptr) break;  // handler ağı yok ettiyse
        ++network_->stats_.delivered;
        if (handler_) handler_(packet);
    }
    return static_cast<int>(due.size());
}

void SimLink::setEnabled(bool enabled) {
    enabled_ = enabled;
    if (!enabled_ && network_ != nullptr) {
        network_->stats_.dropped += inbox_.size();
        inbox_.clear();
    }
}

// ---------------------------------------------------------------------------------------------
// SimNetwork
// ---------------------------------------------------------------------------------------------

SimNetwork::SimNetwork(const SimNetworkParams& params, unsigned seed)
    : params_(params), rng_(seed) {}

SimNetwork::~SimNetwork() {
    for (SimLink* link : links_) link->network_ = nullptr;
}

std::unique_ptr<SimLink> SimNetwork::createLink() {
    std::unique_ptr<SimLink> link(new SimLink(this));
    links_.push_back(link.get());
    return link;
}

void SimNetwork::detach(SimLink* link) {
    links_.erase(std::remove(links_.begin(), links_.end(), link), links_.end());
}

double SimNetwork::randomLatency() {
    const double lo = std::max(0.0, params_.min_latency_s);
    const double hi = std::max(lo, params_.max_latency_s);
    if (hi <= lo) return lo;
    return std::uniform_real_distribution<double>(lo, hi)(rng_);
}

void SimNetwork::broadcast(const SimLink* from, const Bytes& packet) {
    ++stats_.sent;
    std::uniform_real_distribution<double> chance(0.0, 1.0);

    for (SimLink* to : links_) {
        if (to == from && !params_.echo_to_sender) continue;
        if (!to->enabled_) {
            ++stats_.dropped;
            continue;
        }
        if (chance(rng_) < params_.loss_rate) {
            ++stats_.lost;
            continue;
        }
        to->inbox_.emplace(SimLink::Key{now_s_ + randomLatency(), next_order_++}, packet);
        ++stats_.queued;
        if (chance(rng_) < params_.duplicate_rate) {
            to->inbox_.emplace(SimLink::Key{now_s_ + randomLatency(), next_order_++}, packet);
            ++stats_.queued;
            ++stats_.duplicated;
        }
    }
}

}  // namespace kuzgun
