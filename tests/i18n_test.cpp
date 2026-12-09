/*
 * SPDX-License-Identifier: MIT
 */

#include "i18n.h"
#include "offline_zone.h"
#include "track_recorder.h"

#include <cstdio>
#include <set>
#include <string>

namespace {

int failures = 0;

#define CHECK(cond)                                                      \
    do {                                                                 \
        if (!(cond)) {                                                   \
            std::printf("FALLO %s:%d  %s\n", __FILE__, __LINE__, #cond); \
            ++failures;                                                  \
        }                                                                \
    } while (0)

// Los marcadores de printf («%d», «%.0f», «%zu», «%%»), en orden.
std::string specifiers(const char* text) {
    std::string out;
    for (const char* p = text; *p; ++p) {
        if (*p != '%') {
            continue;
        }
        ++p;
        while (*p && std::string(".0123456789-+ #").find(*p) != std::string::npos) {
            ++p;
        }
        while (*p == 'l' || *p == 'z' || *p == 'h') {
            out += *p++;
        }
        if (*p) {
            out += *p;
            out += ' ';
        } else {
            break;
        }
    }
    return out;
}

void test_table() {
    std::set<std::string> seen;
    for (const auto& [es, en] : i18n::table()) {
        CHECK(seen.insert(es).second); // sin claves repetidas
        const bool same = specifiers(es) == specifiers(en);
        if (!same) {
            std::printf("  marcadores distintos: «%s» / «%s»\n", es, en);
        }
        CHECK(same);
        CHECK(std::string(en).size() > 0);
    }
}

void test_language() {
    CHECK(i18n::lang_from_locale("es_ES.UTF-8") == i18n::Lang::Es);
    CHECK(i18n::lang_from_locale("es") == i18n::Lang::Es);
    CHECK(i18n::lang_from_locale("en_GB.UTF-8") == i18n::Lang::En);
    CHECK(i18n::lang_from_locale("C.UTF-8") == i18n::Lang::En);
    CHECK(i18n::lang_from_locale("") == i18n::Lang::En);
    CHECK(i18n::lang_from_code("en", i18n::Lang::Es) == i18n::Lang::En);
    CHECK(i18n::lang_from_code("es", i18n::Lang::En) == i18n::Lang::Es);
    CHECK(i18n::lang_from_code("", i18n::Lang::En) == i18n::Lang::En);
    CHECK(i18n::lang_from_code("fr", i18n::Lang::Es) == i18n::Lang::Es);

    i18n::set_lang(i18n::Lang::Es);
    CHECK(std::string(i18n::tr("Mapa")) == "Mapa");
    CHECK(map::format_bytes(12900000) == "12 MB");
    CHECK(map::format_bytes(1500000) == "1,4 MB");
    CHECK(map::format_count(12345) == "12.345");
    CHECK(gps::format_distance(1500) == "1,5 km");

    i18n::set_lang(i18n::Lang::En);
    CHECK(std::string(i18n::tr("Mapa")) == "Map");
    CHECK(std::string(i18n::tr("no está en la tabla")) == "no está en la tabla");
    CHECK(i18n::tr(std::string("Satélites")) == "Satellites");
    CHECK(map::format_bytes(1500000) == "1.4 MB");
    CHECK(map::format_count(12345) == "12,345");
    CHECK(gps::format_distance(1500) == "1.5 km");
    i18n::set_lang(i18n::Lang::Es);
}

} // namespace

int main() {
    test_table();
    test_language();
    if (failures == 0) {
        std::printf("i18n_test: todo bien\n");
    }
    return failures == 0 ? 0 : 1;
}
