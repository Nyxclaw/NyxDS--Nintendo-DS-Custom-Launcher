#pragma once
#include "storage.hpp"
#include "eclipse.hpp"
#include <cstring>

namespace archive {
class Browser {
public:
    Browser(Inventory& data, const char* root)
        : library(data.games,data.count,data.visible,data.order,data.matches), status(data.status), root(root) {}

    bool filtering() const { return library.filtering(); }

    bool update(eclipse::Key key, bool contact, int x, int y) {
        if (filtering()) {
            library.advanceFilter();
            return !filtering();
        }
        const bool card = library.details();
        if (!controls.browse(library,key,contact,x,y)) return false;
        if (!card && library.details()) missing = !available(root,*library.at(library.position()));
        if (!library.details()) missing = false;
        return true;
    }

    eclipse::View view(int minutes) const {
        auto v = eclipse::snapshot(library,minutes,controls.stats());
        v.archive = true;
        v.missing = missing;
        v.partial = status == Status::incomplete;
        v.editor = controls.editor;
        if (filtering()) {
            v.editor.active = true;
            v.editor.busy = true;
        }
        auto query = library.query();
        if (!query.empty()) std::memcpy(v.filter,query.data(),query.size());
        if (query.empty() && !library.favorites() && !v.count) {
            switch (status) {
            case Status::scanning: v.emptyMessage = "Leyendo la tarjeta..."; break;
            case Status::noCard: v.emptyMessage = "No se pudo leer la R4"; break;
            case Status::noFolder: v.emptyMessage = "Crea /Juegos en la microSD"; break;
            case Status::incomplete: v.emptyMessage = "Lectura incompleta"; break;
            default: v.emptyMessage = "Sin archivos .nds en /Juegos"; break;
            }
        }
        return v;
    }

protected:
    nyx::Library library;
    Status status;
    const char* root;
    eclipse::Controls controls;
    bool missing = false;
};
} // namespace archive
