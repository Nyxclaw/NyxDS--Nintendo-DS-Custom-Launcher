#include "display.hpp"

namespace foundation {
void State::sample(unsigned keys, bool contact, int px, int py) {
    held = keys & 0xfff;
    seen |= held;
    down = contact && px >= 0 && px < width && py >= 0 && py < height;
    if (!down) return;
    x = px;
    y = py;
    for (int i = 0; i < targets; ++i) {
        const int dx = x - targetX[i], dy = y - targetY[i];
        if (dx*dx + dy*dy <= 14*14) hits |= 1u << i;
    }
}

namespace {
using Surface = volatile Pixel*;
constexpr Pixel rgb(unsigned c) {
    return 0x8000 | ((c >> 19) & 31) | ((c >> 6) & 992) | ((c & 248) << 7);
}
constexpr Pixel night = rgb(0x080810), panel = rgb(0x101426), line = rgb(0x343959),
    white = rgb(0xeaeaff), dim = rgb(0xa1a9cd), blue = rgb(0x79cfff),
    lilac = rgb(0xb49aff), plum = rgb(0x322858), mint = rgb(0x85f0cf);

void rect(Surface s, int x, int y, int w, int h, Pixel color) {
    for (int j = y; j < y+h; ++j)
        for (int i = x; i < x+w; ++i) s[j*width+i] = color;
}

// Five columns per glyph, least significant bit at the top.
constexpr unsigned char glyphs[][5] = {
    {126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
    {127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
    {0,65,127,65,0},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
    {127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
    {62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
    {63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},
    {3,4,120,4,3},{97,81,73,69,67},
    {62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},
    {24,20,18,127,16},{39,69,69,69,57},{62,73,73,73,50},{1,113,9,5,3},
    {54,73,73,73,54},{38,73,73,73,62},
    {0,0,96,96,0},{64,48,8,6,1},{8,8,8,8,8}
};

void text(Surface s, int x, int y, const char* str, Pixel color, int scale = 1) {
    for (; *str; ++str, x += 6*scale) {
        const char c = *str;
        if (c == ' ') continue;
        const int k = c >= 'A' && c <= 'Z' ? c-'A' :
                      c >= '0' && c <= '9' ? 26+c-'0' : c == '.' ? 36 : c == '/' ? 37 : 38;
        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 7; ++j)
                if (glyphs[k][i] & (1 << j)) rect(s, x+i*scale, y+j*scale, scale, scale, color);
    }
}

int count(unsigned bits) {
    int result = 0;
    for (; bits; bits &= bits-1) ++result;
    return result;
}

void number(Surface s, int x, int y, int n, int digits, Pixel color) {
    char value[4] = {};
    for (int i = digits-1; i >= 0; --i) {
        value[i] = n < 0 ? '-' : '0' + n%10;
        if (n >= 0) n /= 10;
    }
    text(s, x, y, value, color);
}

// Static landscape, drawn only once. All coordinates are native screen pixels.
void sky(Surface s) {
    constexpr unsigned colors[] = {0x10102a,0x19183b,0x252050,0x332862,0x49367c,
        0x624894,0x815faa,0xa47ac0,0xd49edd};
    for (int y = 0; y < 72; ++y) rect(s,0,y,256,1,rgb(colors[y/8]));
    unsigned seed = 83;
    auto random = [&]() { seed = 1664525u*seed+1013904223u; return seed >> 16; };
    for (int i = 0; i < 86; ++i) {
        int x = 2+random()%252, y = 2+random()%57;
        if ((x < 86 && y < 31) || (x > 202 && y < 22)) continue;
        rect(s,x,y,1,1,i%3 ? dim : white);
        if (!(i%11)) {
            rect(s,x-1,y,3,1,blue);
            rect(s,x,y-2,1,5,white);
        }
    }
    for (int y = -30; y <= 30; ++y) for (int x = -30; x <= 30; ++x) {
        int r = x*x+y*y;
        Pixel c;
        if (r <= 23*23) c = (x-6)*(x-6)+(y+4)*(y+4) < 21*21 ? rgb(0x1a183e) : white;
        else if (r < 25*25) c = lilac;
        else if (r < 27*27 || (r < 30*30 && (x+y)%2 == 0)) c = rgb(0x815abf);
        else continue;
        rect(s,151+x,37+y,1,1,c);
    }
    rect(s,159,29,1,9,white);
    rect(s,157,33,5,1,white);
    constexpr int ridge[][17] = {
        {48,37,49,44,56,46,58,55,64,60,62,51,55,39,47,36,45},
        {53,59,48,56,52,64,58,66,64,69,63,66,57,61,51,56,46},
        {54,66,61,68,74,69,76,80,84,86,83,78,74,68,65,55,58}
    };
    for (int y = 70; y < 90; ++y) {
        rect(s,0,y,256,1,y%4 == 0 ? rgb(0x584887) : rgb(0x363468));
        int half = y-62;
        // Do not rely on argument evaluation order across ARM and x86.
        const int length = half+int(random()%12);
        const int left = 151-half+int(random()%8);
        rect(s,left,y,length,1,y%2 ? lilac : white);
    }
    for (int layer = 0; layer < 3; ++layer) for (int x = 0; x < 256; ++x) {
        auto h = ridge[layer]+x/16;
        int y = h[0]+(h[1]-h[0])*(x%16)/16+int(random()%3)-1;
        int base = layer == 2 ? 90 : 70;
        rect(s,x,y,1,base-y,layer == 2 ? night : layer ? rgb(0x242045) : rgb(0x503b78));
    }
    text(s,10,10,"NYXDS",white,2);
    text(s,11,29,"FOUNDATION",blue);
    text(s,223,12,"0.3",dim);
}

void key(Surface s, int i, const State& a) {
    const int col = i%6, x = col < 4 ? 8+34*col : 144+52*(col-4);
    const int y = i < 6 ? 117 : 152, w = col < 4 ? 30 : 48;
    const bool held = a.held & (1u<<i), seen = a.seen & (1u<<i);
    const Pixel edge = held ? white : seen ? lilac : line;
    const Pixel ink = held ? night : seen ? white : dim;
    const Pixel fill = held ? blue : seen ? plum : panel;
    rect(s,x+2,y,w-4,29,edge);
    rect(s,x,y+2,w,25,edge);
    rect(s,x+2,y+2,w-4,25,fill);
    if (seen) rect(s,x+w/2-3,y+24,6,2,held ? night : lilac);
    if (i < 4) {
        const int cx = x+w/2, cy = y+14;
        for (int j = 0; j <= 5; ++j) {
            int off = (i == 0 || i == 1) ? j-4 : 4-j;
            if (i == 0 || i == 3) rect(s,cx+off,cy-j,1,2*j+1,ink);
            else rect(s,cx-j,cy+off,2*j+1,1,ink);
        }
    } else {
        constexpr const char* labels[] = {"L","R","A","B","X","Y","START","SELECT"};
        const int scale = col < 4 ? 2 : 1;
        const int length = i == 10 ? 5 : i == 11 ? 6 : 1;
        text(s,x+(w-(6*length-1)*scale)/2,y+(29-7*scale)/2,labels[i-4],ink,scale);
    }
}

void field(Surface s, const State& a, int x0, int y0, int x1, int y1) {
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        if (x < 0 || x >= width || y < 27 || y >= 166) continue;
        Pixel c = (x%8 == 0 && y%8 == 0) ? line : panel;
        for (int i = 0; i < targets; ++i) {
            const int dx = x-targetX[i], dy = y-targetY[i], r = dx*dx+dy*dy;
            if (r > 215) continue;
            if (a.hits & (1u << i)) {
                c = mint;
                if ((dx >= -6 && dx <= -2 && dy >= dx+5 && dy <= dx+7) ||
                    (dx >= -2 && dx <= 6 && dy >= 1-dx && dy <= 3-dx)) c = panel;
            } else if (r >= 165 || r <= 10) c = i == 2 ? lilac : blue;
            else c = plum;
        }
        if (a.down) {
            int dx = x-a.x, dy = y-a.y;
            if ((dx == 0 && dy >= -8 && dy <= 8) ||
                (dy == 0 && dx >= -8 && dx <= 8)) c = white;
        }
        s[y*width+x] = c;
    }
}
} // namespace

void draw(Pixel* top, Pixel* bottom, const State& a, const State* old) {
    if (!old) {
        sky(top);
        rect(top,0,90,width,102,night);
        text(top,9,99,"BOTONES",white);
        rect(bottom,0,0,width,27,night);
        text(bottom,9,10,"LAPIZ",white);
        rect(bottom,17,8,2,1,white);
        rect(bottom,18,7,2,1,white);
        text(bottom,139,10,"X",blue);
        text(bottom,199,10,"Y",blue);
        field(bottom,a,0,27,255,165);
    }
    if (!old || a.seen != old->seen) {
        rect(top,205,99,50,7,night);
        number(top,211,99,count(a.seen),2,lilac);
        text(top,226,99,"/ 12",dim);
    }
    if (!old || a.held != old->held || a.seen != old->seen) {
        for (int i = 0; i < buttons; ++i)
            if (!old || (((a.held ^ old->held) | (a.seen ^ old->seen)) & (1u<<i))) key(top,i,a);
    }
    if (!old || a.down != old->down || a.x != old->x || a.y != old->y) {
        rect(bottom,49,10,75,7,night);
        text(bottom,49,10,a.down ? "CONTACTO" : "EN ESPERA",a.down ? mint : dim);
        rect(bottom,151,10,22,7,night);
        rect(bottom,211,10,22,7,night);
        number(bottom,151,10,a.x,3,white);
        number(bottom,211,10,a.y,3,white);
        if (old && old->down) field(bottom,a,old->x-8,old->y-8,old->x+8,old->y+8);
        if (old && a.down) field(bottom,a,a.x-8,a.y-8,a.x+8,a.y+8);
    }
    if (!old || a.hits != old->hits || a.done() != old->done()) {
        if (old) for (int i = 0; i < targets; ++i)
            if ((a.hits ^ old->hits) & (1u<<i))
                field(bottom,a,targetX[i]-15,targetY[i]-15,targetX[i]+15,targetY[i]+15);
        rect(bottom,0,166,width,26,night);
        text(bottom,9,176,a.done() ? "PRUEBA COMPLETA" :
             a.hits == 31 ? "PULSA LOS BOTONES" : "TOCA LOS CIRCULOS",a.done() ? mint : white);
        if (a.hits != 31) {
            rect(bottom,71,174,2,1,white);
            rect(bottom,72,173,2,1,white);
        }
        number(bottom,221,176,count(a.hits),1,blue);
        text(bottom,230,176,"/ 5",dim);
    }
}
} // namespace foundation
