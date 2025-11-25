//1 
#include <iostream>
using namespace std;

int main() {
    int a,b,c,d;
    cout<<"Введіть a b c d:"<<endl;
    cin>>a>>b>>c>>d;

    int res = (17*b + 3012*a)/32 - c*120 + d*127;

    cout<<"Результат: "<<res<<endl;
    return 0;
}


//2 
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdint>
using namespace std;

unsigned char parity(unsigned int x) {
    unsigned char p = 0;
    while (x) { p ^= x&1; x >>= 1; }
    return p;
}

int main() {
    cout<<"1 - шифрувати, 2 - розшифрувати: ";
    int mode; cin>>mode;

    if (mode == 1) {
        char buf[65];
        cin.ignore();
        cin.getline(buf,65);

        int len = strlen(buf);
        if (len < 64) {
            for (int i = len; i < 64; i++) buf[i]=' ';
            buf[64] = 0;
        }

        uint16_t codes[64];

        for (int i = 0; i < 64; i++) {
            unsigned char ch = buf[i];
            unsigned p = i;
            unsigned hi = (ch>>4)&15;
            unsigned lo = ch&15;

            unsigned first = (p&63) | (hi<<6);
            unsigned p1 = parity(first);
            unsigned p2 = parity(lo);

            uint16_t code = 0;
            code |= (p&63);
            code |= (hi<<6);
            code |= (p1<<10);
            code |= (lo<<11);
            code |= (p2<<15);
            codes[i] = code;
        }

        ofstream f("coded15.bin",ios::binary);
        f.write((char*)codes, 64*sizeof(uint16_t));
        f.close();

        cout<<"Записано у coded15.bin"<<endl;
    }
    else {
        ifstream f("coded15.bin",ios::binary);
        uint16_t c[64];
        f.read((char*)c,64*sizeof(uint16_t));
        f.close();

        char out[65];

        for (int i = 0; i < 64; i++) {
            uint16_t code = c[i];
            unsigned p = code&63;
            unsigned hi = (code>>6)&15;
            unsigned p1 = (code>>10)&1;
            unsigned lo = (code>>11)&15;
            unsigned p2 = (code>>15)&1;

            unsigned first = (p&63) | (hi<<6);
            if (parity(first)!=p1 || parity(lo)!=p2) out[i]='?';
            else out[i] = (char)((hi<<4)|lo);
        }
        out[64]=0;

        cout<<out<<endl;
    }
}


//3 
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdint>
using namespace std;

struct Fields {
    unsigned pos:6;
    unsigned hi:4;
    unsigned p1:1;
    unsigned lo:4;
    unsigned p2:1;
};

union Word {
    Fields f;
    uint16_t w;
};

unsigned char parity(unsigned x){
    unsigned char r=0;
    while(x){r^=x&1;x>>=1;}
    return r;
}

int main() {
    cout<<"1 - шифр, 2 - дешифр: ";
    int m; cin>>m;

    if (m==1){
        char t[65];
        cin.ignore(); cin.getline(t,65);

        if (strlen(t)<64){
            for(int i=strlen(t);i<64;i++) t[i]=' ';
            t[64]=0;
        }

        Word w[64];
        for(int i=0;i<64;i++){
            unsigned char c=t[i];
            unsigned p=i;
            unsigned hi=(c>>4)&15;
            unsigned lo=c&15;

            unsigned first=(p&63)|(hi<<6);
            unsigned p1=parity(first);
            unsigned p2=parity(lo);

            w[i].f.pos=p;
            w[i].f.hi=hi;
            w[i].f.p1=p1;
            w[i].f.lo=lo;
            w[i].f.p2=p2;
        }

        ofstream f("coded15_struct.bin",ios::binary);
        for(int i=0;i<64;i++) f.write((char*)&w[i].w,2);
        f.close();
    }
    else{
        ifstream f("coded15_struct.bin",ios::binary);
        char out[65];
        Word W;
        for(int i=0;i<64;i++){
            f.read((char*)&W.w,2);
            unsigned p=W.f.pos;
            unsigned hi=W.f.hi;
            unsigned lo=W.f.lo;

            unsigned first=(p&63)|(hi<<6);
            if(parity(first)!=W.f.p1 || parity(lo)!=W.f.p2) out[i]='?';
            else out[i]=(char)((hi<<4)|lo);
        }
        out[64]=0;
        cout<<out<<endl;
    }
}
