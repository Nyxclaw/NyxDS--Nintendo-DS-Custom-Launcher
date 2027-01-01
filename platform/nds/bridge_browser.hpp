#pragma once
#include "archive.hpp"
#include "bridge.hpp"
#include <cstdio>

namespace bridge {
class Browser : public archive::Browser {
public:
    Browser(archive::Inventory& data, const char* root, Store& store)
        : archive::Browser(data,root), store(store), hasInventory(data.count != 0) {
        const auto& result = store.catalog();
        if (result.error != nyx::Error::ok)
            std::snprintf(error,sizeof error,"PC L%lu %s",static_cast<unsigned long>(result.line),
                          nyx::message(result.error));
    }

    bool update(eclipse::Key key, bool contact, int x, int y) {
        if (filtering()) return archive::Browser::update(key,contact,x,y);
        // In Favorites the selected row may disappear as soon as X is pressed.
        auto* game = library.at(library.position());
        const bool star = game && game->star;
        bool changed = archive::Browser::update(key,contact,x,y);
        if (changed) store.dismissConfirmation();
        if (!game) return changed;
        if (controls.usePC && store.isLocal(*game)) {
            if (star != store.pcStar(*game)) library.apply({nyx::Action::toggleStar});
            if (!library.details()) missing = false;
            store.change(*game,true);
            return true;
        }
        if (star != game->star) store.change(*game,false);
        return changed;
    }

    eclipse::View view(int minutes) const {
        auto v = archive::Browser::view(minutes);
        v.bridge = store.status();
        v.warning = store.warning();
        if (!v.warning && *error) v.warning = error;
        if (auto* game = library.at(library.position())) {
            v.local = store.isLocal(*game);
            v.pcStar = store.pcStar(*game);
        }
        if (v.emptyMessage && status == archive::Status::ready && hasInventory)
            v.emptyMessage = "Revisa Ocultos en Companion";
        return v;
    }

private:
    Store& store;
    char error[64]{};
    bool hasInventory = false;
};
} // namespace bridge
