/*
 * SPDX-License-Identifier: MIT
 */

#include "i18n.h"

#include <cstdlib>
#include <cstring>
#include <unordered_map>

namespace i18n {
namespace {

Lang g_lang = Lang::Es;

// Español → inglés. Los que llevan %d, %s… tienen que llevar los mismos y en el mismo orden
// (lo comprueba tests/gps_model_test.cpp).
const std::vector<std::pair<const char*, const char*>> kTable = {
    // Menú y títulos
    {"IGN GPS", "IGN GPS"},
    {"Mapa", "Map"},
    {"IGN en vivo con tu track", "Live IGN map with your track"},
    {"Satélites", "Satellites"},
    {"Cielo, precisión y altitud", "Sky, accuracy and altitude"},
    {"Tracks", "Tracks"},
    {"Grabar y ver GPX", "Record and view GPX"},
    {"Mapas offline", "Offline maps"},
    {"Descargar una zona", "Download an area"},
    {"ENTER abrir  F/X mover  L English  ESC largo: salir", "ENTER open  F/X move  L Español  hold ESC: exit"},
    {"Español", "English"},
    // Ayuda
    {"Teclas", "Keys"},
    {"Mover", "Move"},
    {"Abrir", "Open"},
    {"Claro / oscuro", "Light / dark"},
    {"Idioma: English / español", "Language: English / español"},
    {"MANTENER ESC", "HOLD ESC"},
    {"Salir", "Exit"},
    {"Flechas", "Arrows"},
    {"Mover el mapa", "Pan the map"},
    {"Centrar en mi posición", "Centre on my position"},
    {"Acercar / alejar", "Zoom in / out"},
    {"Grabar / parar track", "Record / stop track"},
    {"Mapa: topo / satélite / base", "Map: topo / satellite / base"},
    {"Online  ·  descargar zona", "Online  ·  download area"},
    {"Círculos", "Circles"},
    {"Horizonte, 30° y 60°", "Horizon, 30° and 60°"},
    {"Relleno", "Filled"},
    {"Se usa para la posición", "Used for the position"},
    {"Tenue", "Faint"},
    {"A la vista, sin señal", "In view, no signal"},
    {"Volver", "Back"},
    {"Elegir", "Choose"},
    {"Grabar / ver en el mapa", "Record / show on the map"},
    {"Grabar / parar", "Record / stop"},
    {"Borrar (dos veces)", "Delete (twice)"},
    {"Quitar track del mapa", "Remove track from the map"},
    {"Elegir fila", "Choose a row"},
    {"Cambiar valor", "Change the value"},
    {"Descargar", "Download"},
    {"Cancelar / volver", "Cancel / back"},
    {"MAPA", "MAP"},
    {"Fn+H / ESC  cerrar    Fn+J  captura", "Fn+H / ESC  close    Fn+J  screenshot"},
    // Avisos
    {"Guardada en ", "Saved to "},
    {"No se pudo capturar: ", "Screenshot failed: "},
    {"Mantén ", "Hold "},
    {" para salir", " to exit"},
    // Mapa
    {"Topográfico", "Topographic"},
    {"Satélite", "Satellite"},
    {"  · libre", "  · free"},
    {"Buscando satélites…%s  z%d%s", "Searching for satellites…%s  z%d%s"},
    {" (gris: última posición)", " (grey: last position)"},
    {"online · bajando %zu/%zu", "online · downloading %zu/%zu"},
    // Satélites
    {"O", "W"}, // oeste
    {"+%d sin situar", "+%d not placed"},
    {"Sin posición", "No fix"},
    {"Precisión ≈ ±%.0f m", "Accuracy ≈ ±%.0f m"},
    {"Precisión —", "Accuracy —"},
    {"Hora —", "Time —"},
    // Tracks
    {"grabando", "recording"},
    {"ilegible", "unreadable"},
    {"■ Parar y guardar", "■ Stop and save"},
    {" · sin señal", " · no signal"},
    {"● Grabar track nuevo", "● Record a new track"},
    {"aún no hay tracks", "no tracks yet"},
    {"ENTER abrir   D borrar   Q quitar del mapa   R grabar", "ENTER open   D delete   Q remove from map   R record"},
    {"D otra vez: borrar este track     ESC: no", "D again: delete this track     ESC: no"},
    {"ENTER parar y guardar en ~/Tracks", "ENTER stop and save to ~/Tracks"},
    {"ENTER empezar a grabar (sigue aunque salgas)", "ENTER start recording (keeps going if you leave)"},
    {"No se puede borrar: se está grabando", "Can't delete it: it's recording"},
    {"Borrado ", "Deleted "},
    {"Track quitado del mapa", "Track removed from the map"},
    {"Parado (sin puntos, no se guardó)", "Stopped (no points, not saved)"},
    {"Guardado en ~/Tracks/", "Saved to ~/Tracks/"},
    {"Grabando… puedes volver al mapa", "Recording… you can go back to the map"},
    {"No se pudo leer ", "Couldn't read "},
    // Mapas offline
    {"Carpeta de maps.conf", "Folder in maps.conf"},
    {"Interna (SD del sistema)", "Internal (system SD)"},
    {"Zona", "Area"},
    {"Radio", "Radius"},
    {"Zoom mín.", "Min zoom"},
    {"Zoom máx.", "Max zoom"},
    {"Guardar en", "Save to"},
    {"Alrededor del mapa", "Around the map"},
    {"Los tres", "All three"},
    {"zona entera", "whole area"},
    {"‹ máx. › (%d)", "‹ max › (%d)"},
    {"‹ %d ›  (máx. %d)", "‹ %d ›  (max %d)"},
    {"%s teselas · ~%s   (z%d: %s)", "%s tiles · ~%s   (z%d: %s)"},
    {"Libre: %s  ·  %s", "Free: %s  ·  %s"},
    {"Libre: ¿?  ·  %s", "Free: ?  ·  %s"},
    {"✖ Demasiado (máx. %s teselas): baja el zoom máx.", "✖ Too much (max %s tiles): lower the max zoom"},
    {"✖ No cabe: faltan %s", "✖ Doesn't fit: %s short"},
    {"⚠ Cabe justo: usaría el %.0f %% del espacio libre", "⚠ Just fits: would use %.0f %% of the free space"},
    {"✔ Cabe. Lo que ya tengas no se vuelve a bajar.", "✔ Fits. Tiles already saved are skipped."},
    {"F/X fila   Z/C cambiar   ENTER descargar", "F/X row   Z/C change   ENTER download"},
    {"F/X fila   Z/C cambiar", "F/X row   Z/C change"},
    {"Bajando %s (%zu/%zu) · %s (z%d–%d)", "Downloading %s (%zu/%zu) · %s (z%d–%d)"},
    {"Bajando %s · %s (z%d–%d)", "Downloading %s · %s (z%d–%d)"},
    {"✔ Hecho: %s · %s", "✔ Done: %s · %s"},
    {"Cancelado (lo bajado se queda)", "Cancelled (what was downloaded stays)"},
    {"✖ Parado: %s", "✖ Stopped: %s"},
    {"%s / %s teselas  ·  %d %%", "%s / %s tiles  ·  %d %%"},
    {"Nuevas %s (%s) · ya estaban %s · fallos %s", "New %s (%s) · already there %s · failed %s"},
    {"ESC cancelar (lo bajado se queda)", "ESC cancel (what was downloaded stays)"},
    {"ENTER / ESC volver", "ENTER / ESC back"},
    {"Sin espacio en la tarjeta", "No space left on the card"},
    {"Sin conexión (o el IGN no responde)", "No connection (or the IGN isn't answering)"},
    // Zonas (los nombres propios se quedan; sólo lo que no lo es)
    {"Pirineo central", "Central Pyrenees"},
    {"Madrid ciudad", "Madrid city"},
};

const std::unordered_map<std::string, const char*>& english() {
    static const std::unordered_map<std::string, const char*> map = [] {
        std::unordered_map<std::string, const char*> m;
        for (const auto& [es, en] : kTable) {
            m.emplace(es, en);
        }
        return m;
    }();
    return map;
}

} // namespace

void set_lang(Lang lang) {
    g_lang = lang;
}

Lang lang() {
    return g_lang;
}

const char* code(Lang lang) {
    return lang == Lang::En ? "en" : "es";
}

Lang lang_from_locale(const std::string& locale) {
    return locale.rfind("es", 0) == 0 ? Lang::Es : Lang::En;
}

Lang lang_from_environment() {
    for (const char* name : {"LC_ALL", "LC_MESSAGES", "LANG"}) {
        const char* value = std::getenv(name);
        if (value && *value) {
            return lang_from_locale(value);
        }
    }
    return Lang::En;
}

Lang lang_from_code(const std::string& code, Lang fallback) {
    if (code == "es") {
        return Lang::Es;
    }
    if (code == "en") {
        return Lang::En;
    }
    return fallback;
}

const char* tr(const char* es) {
    if (g_lang == Lang::Es || !es) {
        return es;
    }
    const auto it = english().find(es);
    return it != english().end() ? it->second : es;
}

std::string tr(const std::string& es) {
    return tr(es.c_str());
}

char decimal_separator() {
    return g_lang == Lang::Es ? ',' : '.';
}

char thousands_separator() {
    return g_lang == Lang::Es ? '.' : ',';
}

const std::vector<std::pair<const char*, const char*>>& table() {
    return kTable;
}

} // namespace i18n
