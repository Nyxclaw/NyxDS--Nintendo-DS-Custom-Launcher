#include "eclipse.hpp"
#include "font.hpp"
#include <algorithm>
#ifdef __NDS__
#include <nds/dma.h>
#endif

namespace eclipse {
using std::string_view;

void Metrics::record(unsigned usec, bool changed) {
    ++frames;
    if (changed) ++updates;
    peakUs = std::max(peakUs, usec);
    if (usec > 16666) ++overBudget;
}

View snapshot(const nyx::Library& library, int minutes, bool stats) {
    View v{{}, library.first(), library.position(), library.size(), minutes,
           library.favorites(), library.details(), stats};
    for (int i = 0; i < nyx::rows; ++i)
        if (auto* game = library.at(v.first + i)) v.items[i] = {game->path, game->star};
    return v;
}

namespace {
using Surface = volatile Pixel*;
constexpr Pixel rgb(unsigned c) {
    return 0x8000 | ((c >> 19) & 31) | ((c >> 6) & 992) | ((c & 248) << 7);
}
constexpr Pixel night = rgb(0x080810), panel = rgb(0x101426), line = rgb(0x2c3050),
    white = rgb(0xeaeaff), dim = rgb(0xa1a9cd), blue = rgb(0x79cfff),
    lilac = rgb(0xb49aff), plum = rgb(0x322858), gold = rgb(0xffd78a);

void rect(Surface s, int x, int y, int w, int h, Pixel color) {
#ifdef __NDS__
    // A full-width band is contiguous in VRAM. Short strokes and glyphs
    // cost less as direct writes than setting up a transfer for each one.
    if (w >= 64) {
        auto* dst = const_cast<Pixel*>(s) + y*width + x;
        if (w == width) {
            dmaFillWords(color | (unsigned(color) << 16), dst, w*h*sizeof(Pixel));
        } else {
            for (int j = 0; j < h; ++j) dmaFillHalfWords(color, dst+j*width, w*sizeof(Pixel));
        }
        return;
    }
#endif
    for (int j = y; j < y+h; ++j)
        for (int i = x; i < x+w; ++i) s[j*width+i] = color;
}

// Lowercase columns include two extra bits for descenders. The cell is 7x12.
constexpr unsigned short lower[][5] = {
    {32,84,84,84,120},{127,68,68,68,56},{56,68,68,68,40},{56,68,68,68,127},
    {56,84,84,84,24},{8,126,9,1,2},{56,324,324,324,252},{127,4,4,4,120},
    {0,68,125,64,0},{128,256,260,253,0},{127,16,40,68,0},{0,65,127,64,0},
    {124,4,120,4,120},{124,4,4,4,120},{56,68,68,68,56},{508,68,68,68,56},
    {56,68,68,68,508},{124,8,4,4,8},{72,84,84,84,36},{4,63,68,64,32},
    {60,64,64,64,124},{28,32,64,32,28},{60,64,56,64,60},{68,40,16,40,68},
    {60,320,320,320,252},{68,100,84,76,68}
};

// The font covers ASCII and precomposed Spanish letters. Consume an unknown
// UTF-8 code point as one placeholder, without stepping past the string.
unsigned letter(string_view& str) {
    unsigned c = static_cast<unsigned char>(str.front());
    str.remove_prefix(1);
    if (c < 128) return c;
    if (c == 0xc3 && !str.empty()) {
        c = static_cast<unsigned char>(str.front()) + 64;
        str.remove_prefix(1);
        return c;
    }
    while (!str.empty() && (str.front() & 0xc0) == 0x80) str.remove_prefix(1);
    return '-';
}

void text(Surface s, int x, int y, string_view str, Pixel color, int scale = 1, int limit = width, bool uppercase = false) {
    while (!str.empty() && x + 5*scale <= limit) {
        unsigned c = letter(str);
        if (uppercase && ((c >= 'a' && c <= 'z') || c >= 224)) c -= 32;
        const bool acuteI = c == 237;
        auto dot = [&](int i, int j) { rect(s, x+i*scale, y+j*scale, scale, scale, color); };
        if (c >= 192) {
            const bool capital = c < 224;
            const int base = capital ? 0 : 2;
            switch (c | 32) {
            case 225: c = 'a'; break;
            case 233: c = 'e'; break;
            case 237: c = 'i'; break;
            case 243: c = 'o'; break;
            case 250: c = 'u'; break;
            case 241: c = 'n'; break;
            default: c = '-'; break;
            }
            if (c == 'n') {
                dot(0,base+1); dot(1,base); dot(2,base); dot(3,base+1); dot(4,base);
            } else if (c != '-') {
                dot(3,base); dot(2,base+1);
            }
            if (capital && c != '-') c -= 32;
        }
        if (c == ':') { dot(2,5); dot(2,9); }
        else if (c != ' ') {
            const int k = c >= 'A' && c <= 'Z' ? c-'A' :
                c >= '0' && c <= '9' ? 26+c-'0' : c == '.' ? 36 : c == '/' ? 37 : 38;
            for (int i = 0; i < 5; ++i) {
                const auto bits = c >= 'a' && c <= 'z' ? lower[c-'a'][i] : font::glyphs[k][i];
                for (int j = 0; j < 9; ++j) if ((bits & (1 << j)) && !(acuteI && j == 0)) dot(i, j+3);
            }
        }
        x += 7*scale;
    }
}

void number(Surface s, int x, int y, unsigned n, int digits, Pixel color) {
    char buf[10];
    for (int i = digits-1; i >= 0; --i) {
        buf[i] = '0' + n%10;
        n /= 10;
    }
    text(s, x, y, string_view(buf, digits), color);
}

void star(Surface s, int x, int y, Pixel color) {
    constexpr int half[] = {0,1,1,2,6,5,4,3,3,4,4,5};
    for (int i = 0; i < 12; ++i) {
        const int w = half[i];
        if (i < 10) rect(s,x+6-w,y+i,2*w+1,1,color);
        else {
            rect(s,x+6-w,y+i,2*(12-i),1,color);
            rect(s,x+7+w-2*(12-i),y+i,2*(12-i),1,color);
        }
    }
}

string_view file(string_view path) { return path.substr(path.rfind('/') + 1); }
string_view folder(string_view path) { return path.substr(0, path.rfind('/')); }
string_view title(string_view path) {
    const auto name = file(path);
    return name.substr(0, name.rfind('.'));
}

void cover(Surface s, string_view name) {
    // Layered ridges, a crescent and a different sky for each title.
    unsigned seed = 17;
    for (unsigned char c : name) seed = seed*31 + c;
    constexpr Pixel sky[][5] = {
        {rgb(0x1f1c4a),rgb(0x3c2f77),rgb(0x7051af),rgb(0xab77ce),rgb(0xfcacce)},
        {rgb(0x102444),rgb(0x203f70),rgb(0x326b9e),rgb(0x509fc1),rgb(0x8ce6db)},
        {rgb(0x281945),rgb(0x4e295b),rgb(0x884065),rgb(0xbc6483),rgb(0xffb08e)}
    };
    const auto& palette = sky[seed%3];
    rect(s,10,32,88,120,line);
    for (int i = 0; i < 5; ++i) rect(s,11,33+15*i,86,15,palette[i]);
    rect(s,11,108,86,43,panel);
    for (int i = 0; i < 40; ++i) {
        seed = seed*1664525 + 1013904223;
        int x = 14+(seed>>16)%80, y = 36+(seed>>8)%55;
        rect(s,x,y,1,1,white);
        if (i%10 == 0) {
            rect(s,x-1,y,3,1,white);
            rect(s,x,y-2,1,5,white);
        }
    }
    for (int j = -20; j <= 20; ++j) for (int i = -20; i <= 20; ++i) {
        const int r = i*i+j*j;
        if (r <= 17*17 && (i-6)*(i-6)+(j+5)*(j+5) > 15*15)
            s[(65+j)*width+54+i] = white;
        else if (r >= 19*19 && r <= 20*20 && (i+j)%2 == 0)
            s[(65+j)*width+54+i] = palette[4];
    }
    for (int layer = 0; layer < 3; ++layer) {
        constexpr int heights[][7] = {
            {95,81,99,88,101,87,94}, {92,101,93,103,96,105,92}, {100,107,102,110,108,99,102}
        };
        for (int x = 0; x < 86; ++x) {
            const auto* ridge = heights[layer] + x/15;
            const int y = ridge[0] + (ridge[1]-ridge[0]) * (x%15)/15;
            rect(s,x+11,y,1,111-y,layer == 2 ? panel : palette[1-layer]);
        }
    }
    // First and last initials, retaining accented letters.
    const auto last = name.find_last_of(' ');
    text(s,last == name.npos ? 48 : 39,116,name,white,2,last == name.npos ? 58 : 49,true);
    if (last != name.npos) text(s,57,116,name.substr(last+1),palette[4],2,67,true);
    rect(s,38,143,32,1,palette[3]);
}

void heading(Surface s, string_view name) {
    int y = 52;
    while (!name.empty() && y <= 100) {
        auto tail = name;
        for (int i = 0; i < 10 && !tail.empty(); ++i) letter(tail);
        auto length = name.size() - tail.size();
        if (!tail.empty() && tail.front() != ' ') {
            auto space = name.rfind(' ', length);
            if (space != name.npos && space) length = space;
        }
        text(s,110,y,name.substr(0,length),white,2);
        name.remove_prefix(length);
        while (!name.empty() && name.front() == ' ') name.remove_prefix(1);
        y += 24;
    }
}

// Keep both ends of a long label. Truncate only at UTF-8 boundaries.
void compact(Surface s, int x, int y, string_view value, int cells, Pixel color) {
    auto tail = value;
    int length = 0;
    while (!tail.empty()) { letter(tail); ++length; }
    if (length <= cells) { text(s,x,y,value,color); return; }
    const int left = (cells-3)/2;
    const int right = cells-3-left;
    tail = value;
    for (int i = 0; i < length-right; ++i) letter(tail);
    text(s,x,y,value,color,1,x+7*left);
    text(s,x+7*left,y,"...",dim);
    text(s,x+7*(left+3),y,tail,color);
}

void upper(Surface s, const View& v, const View* old) {
    if (!old || v.favorites != old->favorites) {
        rect(s,0,0,256,24,panel);
        text(s,10,6,"NyxDS",lilac);
        rect(s,55,6,1,12,line);
        text(s,66,6,v.favorites ? "Favoritos" : "Todos",white);
    }
    if (!old || v.minutes != old->minutes || v.favorites != old->favorites) {
        rect(s,211,6,35,12,panel);
        if (v.minutes < 0) text(s,211,6,"--:--",blue);
        else {
            number(s,211,6,v.minutes/60,2,blue);
            text(s,225,6,":",blue);
            number(s,232,6,v.minutes%60,2,blue);
        }
    }
    auto item = v.focus();
    if (!old) rect(s,0,24,256,136,night);
    if (!old || item.path != old->focus().path || v.bridge != old->bridge || v.local != old->local) {
        rect(s,108,32,148,96,night);
        const auto name = v.count ? title(item.path) : "Nyx DS";
        cover(s,name);
        text(s,110,33,v.archive ? (v.partial ? "LISTA PARCIAL" : v.bridge ? v.bridge : "SOLO LECTURA") : "ECLIPSE  /  DEMO",v.partial ? gold : blue);
        heading(s,v.count ? name : "Sin juegos");
    }
    if (!old || item.star != old->focus().star || v.local != old->local || v.count != old->count) {
        rect(s,108,129,148,23,night);
        if (v.count) {
            star(s,110,135,item.star ? gold : line);
            text(s,131,135,v.local ? (item.star ? "Favorito / DS" : "Sin marcar / DS") : (item.star ? "Favorito" : "Sin marcar"),item.star ? gold : dim);
        }
    }
    if (!old || v.position != old->position || v.count != old->count || v.warning != old->warning || item.path != old->focus().path) {
        rect(s,0,160,256,32,panel);
        if (v.archive) {
            if (v.warning) {
                compact(s,10,170,v.warning,34,gold);
                return;
            }
            compact(s,10,170,folder(item.path),22,dim);
            number(s,176,170,v.count ? v.position+1 : 0,4,lilac);
            text(s,208,170,"/",dim);
            number(s,220,170,v.count,4,white);
            return;
        }
        text(s,10,170,folder(item.path),dim,1,180);
        number(s,192,170,v.count ? v.position+1 : 0,2,lilac);
        text(s,213,170,"/",dim);
        number(s,232,170,v.count,2,white);
    }
}

void row(Surface s, int i, const View& v) {
    const int y = bar + rowHeight*i;
    const Row& item = v.items[i];
    const bool focus = v.position == v.first+i && !item.path.empty();
    rect(s,0,y,256,rowHeight,night);
    if (item.path.empty()) return;
    if (focus) {
        rect(s,4,y+1,248,26,lilac);
        rect(s,9,y+2,242,24,plum);
    } else rect(s,11,y+27,234,1,line);
    if (v.archive) {
        number(s,13,y+8,v.first+i+1,4,focus ? lilac : dim);
        compact(s,48,y+8,title(item.path),25,white);
    } else {
        number(s,15,y+8,v.first+i+1,2,focus ? lilac : dim);
        text(s,40,y+8,title(item.path),white,1,225);
    }
    if (item.star) star(s,229,y+8,gold);
}

void actions(Surface s, const View& v) {
    rect(s,0,footer,256,28,panel);
    if (!v.stats && !v.count && v.emptyMessage) {
        text(s,12,172,v.bridge ? "Bridge 0.6" : "Archive 0.5",dim);
        return;
    }
    if (!v.stats && !v.count && v.filter[0]) {
        text(s,12,172,"B  Limpiar búsqueda",blue);
        return;
    }
    if (v.stats || !v.count) {
        text(s,14,172,v.stats ? "B  Volver" : "B  Volver a Todos",blue);
        return;
    }
    text(s,14,172,v.card ? "B  Volver" : "A  Ficha",blue);
    rect(s,split,170,1,16,line);
    text(s,127,172,v.focus().star ? "X  Quitar favorito" : "X  Marcar favorito",lilac);
}

void details(Surface s, const View& v) {
    const auto& item = v.focus();
    rect(s,0,0,256,footer,night);
    rect(s,0,0,256,bar,plum);
    text(s,12,6,"Ficha del juego",white);
    if (item.star) star(s,230,6,gold);
    if (v.archive) {
        text(s,12,32,v.missing ? "Archivo no disponible" : "Archivo .nds",v.missing ? gold : blue);
        auto name = file(item.path);
        for (int i = 0; i < 3 && !name.empty(); ++i) {
            if (i == 2) compact(s,12,49+15*i,name,33,white);
            else {
                text(s,12,49+15*i,name,white,1,243);
                for (int j = 0; j < 33 && !name.empty(); ++j) letter(name);
            }
        }
        compact(s,12,101,folder(item.path),33,dim);
        rect(s,12,123,232,1,line);
        if (v.bridge) {
            if (v.local) {
                rect(s,12,128,232,30,plum);
                text(s,20,137,"Y  Usar valor de PC",white);
                text(s,206,137,v.pcStar ? "Sí" : "No",lilac);
            } else text(s,12,136,"Favorito según PC",blue);
            return;
        }
        text(s,12,136,v.missing ? "Revisa la tarjeta y reinicia" : "Solo lectura / Sin ejecución",blue);
        return;
    }
    text(s,12,37,"Archivo de ejemplo",blue);
    text(s,12,54,file(item.path),white);
    text(s,12,71,folder(item.path),dim);
    rect(s,12,99,232,1,line);
    text(s,12,114,"Vista previa",lilac);
    text(s,12,132,"Esta demo no ejecuta juegos.",dim);
}

void keyboard(Surface s, const Editor& e) {
    rect(s,0,0,width,height,night);
    rect(s,0,0,width,36,panel);
    text(s,10,3,e.busy ? "Buscando..." : e.noInitial ? "Sin títulos con esa inicial" : "Buscar por título",blue);
    text(s,10,19,e.text,white);
    rect(s,10+7*string_view(e.text).size(),29,5,1,lilac);
    for (int i = 0; i < 36; ++i) {
        const int x = i%9*256/9, y = 40+i/9*25;
        rect(s,x+2,y,25,22,i == e.selected ? lilac : panel);
        text(s,x+12,y+5,{alphabet+i,1},i == e.selected ? night : white);
    }
    text(s,6,145,"L Espacio",dim);
    text(s,84,145,"START Ir a",blue);
    text(s,185,145,"Limpiar",dim);
    rect(s,0,footer,256,28,plum);
    text(s,6,172,"B Volver",white);
    text(s,86,172,"X Borrar",white);
    text(s,178,172,"Y Buscar",white);
}

void performance(Surface s, const Metrics& m) {
    rect(s,0,0,256,footer,night);
    rect(s,0,0,256,bar,plum);
    text(s,12,6,"Rendimiento",white);
    const char* labels[] = {"Cuadros", "Acciones", "Pico en us", "Sobre 16.67 ms"};
    const unsigned values[] = {m.frames, m.updates, m.peakUs, m.overBudget};
    for (int i = 0; i < 4; ++i) {
        text(s,12,36+24*i,labels[i],dim);
        number(s,189,36+24*i,values[i],8,blue);
    }
    text(s,12,140,"Entrada y dibujo sin espera",white);
}
} // namespace

void draw(Pixel* top, Pixel* bottom, const View& v, const Metrics& m, const View* old) {
    upper(top,v,old);
    if (v.editor.active) {
        if (!old || !old->editor.active || old->editor.busy != v.editor.busy ||
            old->editor.selected != v.editor.selected ||
            old->editor.noInitial != v.editor.noInitial || string_view(old->editor.text) != v.editor.text)
            keyboard(bottom,v.editor);
        return;
    }
    const bool reset = !old || old->editor.active || string_view(old->filter) != v.filter ||
                       old->emptyMessage != v.emptyMessage || old->card != v.card || old->local != v.local || old->stats != v.stats ||
                       old->favorites != v.favorites || !old->count != !v.count;
    if (reset || old->focus().star != v.focus().star) actions(bottom,v);
    if (v.stats) {
        if (reset) performance(bottom,m);
    } else if (v.card) {
        if (reset || old->focus().star != v.focus().star) details(bottom,v);
    } else {
        if (reset && v.archive) {
            rect(bottom,0,0,256,bar,panel);
            rect(bottom,v.favorites ? 66 : 0,22,v.favorites ? 92 : 66,2,lilac);
            text(bottom,8,5,"Todos",v.favorites ? dim : white);
            text(bottom,77,5,"Favoritos",v.favorites ? white : dim);
            if (v.filter[0]) compact(bottom,162,5,v.filter,8,gold);
            else text(bottom,162,5,"Y Buscar",blue);
            text(bottom,230,5,"...",dim);
        } else if (reset) {
            rect(bottom,0,0,256,bar,panel);
            rect(bottom,v.favorites ? tabWidth : 0,22,v.favorites ? statsX-tabWidth : tabWidth,2,lilac);
            text(bottom,12,5,"L Todos",v.favorites ? dim : white);
            text(bottom,92,5,"R Favoritos",v.favorites ? white : dim);
            text(bottom,200,5,"START",blue);
        }
        if (v.count) {
            for (int i = 0; i < nyx::rows; ++i) {
                if (reset || v.first != old->first || v.items[i].star != old->items[i].star ||
                    v.items[i].path != old->items[i].path ||
                    (v.position == v.first+i) != (old->position == old->first+i)) row(bottom,i,v);
            }
        } else if (reset) {
            rect(bottom,0,bar,256,footer-bar,night);
            if (v.emptyMessage) {
                text(bottom,17,74,v.emptyMessage,white);
                text(bottom,17,98,v.bridge ? v.bridge : "Archive / Solo lectura",blue);
                return;
            }
            if (v.filter[0]) {
                text(bottom,68,66,"Sin coincidencias",white);
                rect(bottom,48,108,160,32,plum);
                text(bottom,72,118,"Limpiar búsqueda",lilac);
                return;
            }
            star(bottom,121,49,gold);
            text(bottom,59,73,"Aún no hay favoritos",white);
            rect(bottom,48,108,160,32,plum);
            text(bottom,80,118,"Volver a Todos",lilac);
        }
    }
}
} // namespace eclipse
