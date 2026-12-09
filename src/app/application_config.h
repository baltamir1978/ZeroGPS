/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <string>

namespace app {

// El tema y el idioma. Lo del GPS (mapa, posición, carpeta de teselas) va en maps.conf.
struct ApplicationConfig {
    bool dark_mode = true;
    std::string language; // "es", "en"; vacío = el del sistema (LANG)
};

bool load_application_config(const std::string& path,
                             ApplicationConfig& config,
                             std::string& error);
bool save_application_config(const std::string& path,
                             const ApplicationConfig& config,
                             std::string& error);

} // namespace app
