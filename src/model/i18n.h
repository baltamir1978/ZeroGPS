/*
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <string>
#include <utility>
#include <vector>

// Dos idiomas, español e inglés (lo pidió ShadowXGP en la tienda el 9-dic-2026). El texto en
// español es la clave: el código sigue leyéndose igual y tr("Mapa") da "Map" en inglés. Lo que
// no está en la tabla sale tal cual (la prueba tests/i18n_coverage.py avisa si falta alguno).
namespace i18n {

enum class Lang { Es, En };

void set_lang(Lang lang);
Lang lang();
const char* code(Lang lang); // "es", "en"

// Del valor de LANG / LC_ALL / LC_MESSAGES: «es…» es español; cualquier otro, inglés.
Lang lang_from_locale(const std::string& locale);
// Del entorno del proceso (LC_ALL, luego LC_MESSAGES, luego LANG).
Lang lang_from_environment();
// "es" / "en" (de zerogps.conf); otra cosa → `fallback`.
Lang lang_from_code(const std::string& code, Lang fallback);

const char* tr(const char* es);
std::string tr(const std::string& es);

// Coma decimal y punto de millares en español; al revés en inglés.
char decimal_separator();
char thousands_separator();

// Toda la tabla (para las pruebas).
const std::vector<std::pair<const char*, const char*>>& table();

} // namespace i18n
