// onboard/formation/slot_assignment.cpp
//
// NE YAPAR
//   Atamayı hesaplar.
//
// NASIL YAPAR
//   Mesafe kareleri toplamı en küçük atama (Hungarian algoritması); yollar daha az kesişir.
//   Eşitlikte küçük ID önce gelir, aynı girdi her uçakta aynı sonucu verir. İHA ayrılınca
//   yeniden atama yapılmaz.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/formation/slot_assignment.hpp

#include "onboard/formation/slot_assignment.hpp"

#include <limits>

namespace kuzgun {

std::vector<int> assignSlots(const std::vector<Vec3>& drones, const std::vector<Vec3>& slots) {
    const std::size_t n = drones.size();
    if (n == 0 || slots.size() != n) return {};

    // Maliyet: mesafenin karesi. Çok küçük bir i*j payı eşitlikte sonucu sabitler: toplam
    // i*j en büyük olan atama seçilir, bu da küçük İHA'ya küçük slot demektir ve her uçak aynı
    // girdiyle aynı sonucu bulur.
    std::vector<std::vector<double>> cost(n + 1, std::vector<double>(n + 1, 0.0));
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            const Vec3 d = drones[i] - slots[j];
            cost[i + 1][j + 1] = d.north * d.north + d.east * d.east + d.down * d.down +
                                 -1e-9 * static_cast<double>(i * j);
        }
    }

    // Macar algoritması (potansiyellerle, O(n^3)).
    const double inf = std::numeric_limits<double>::infinity();
    std::vector<double> u(n + 1, 0.0), v(n + 1, 0.0);
    std::vector<std::size_t> p(n + 1, 0), way(n + 1, 0);
    for (std::size_t i = 1; i <= n; ++i) {
        p[0] = i;
        std::size_t j0 = 0;
        std::vector<double> minv(n + 1, inf);
        std::vector<bool> used(n + 1, false);
        do {
            used[j0] = true;
            const std::size_t i0 = p[j0];
            double delta = inf;
            std::size_t j1 = 0;
            for (std::size_t j = 1; j <= n; ++j) {
                if (used[j]) continue;
                const double cur = cost[i0][j] - u[i0] - v[j];
                if (cur < minv[j]) {
                    minv[j] = cur;
                    way[j] = j0;
                }
                if (minv[j] < delta) {
                    delta = minv[j];
                    j1 = j;
                }
            }
            for (std::size_t j = 0; j <= n; ++j) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            const std::size_t j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }

    std::vector<int> result(n, -1);
    for (std::size_t j = 1; j <= n; ++j) result[p[j] - 1] = static_cast<int>(j - 1);
    return result;
}

}  // namespace kuzgun