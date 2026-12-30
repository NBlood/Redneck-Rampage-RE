char* lut0; // dword_1DC1C8
char* lut30; // dword_1DC1CC
char* lut33; // dword_1DC1D0
char* lut23; // dword_1DC1D4
char* lut8_store; // dword_1DC1D8
signed char byte_11A3E0[] = {
    0, 0, 1, 1, 1, 32, 16, 24, 12, 12, 12, 24, 24, 24, 32,
    32, 32, 32, 0, 0, 0, 0, 0, 0, 0, 0
}; // fixme
#include "duke3d.h"

void setfog(short fogtype) // sub_86730
{
    static char make_tables = 0; // byte_11A3FA
    if (!make_tables)
    {
        short i;
        char table[768];
        make_tables = 1;
        lut0 = palookup[0];
        lut30 = palookup[30];
        lut33 = palookup[33];
        lut23 = palookup[23];
        lut8_store = palookup[8];
        for (i = 0; i < 256; i++)
        {
            table[i] = i;
        }
        makepalookup(50,table,byte_11A3E0[8],byte_11A3E0[9],byte_11A3E0[10], 1);
        makepalookup(51,table,byte_11A3E0[8],byte_11A3E0[9],byte_11A3E0[10], 1);
    }
    if (!fogtype)
    {
        palookup[0] = lut0;
        palookup[30] = lut30;
        palookup[33] = lut33;
        palookup[23] = lut23;
        palookup[8] = lut8_store;
    }
    else if (fogtype == 2)
    {
        palookup[0] = palookup[50];
        palookup[30] = palookup[51];
        palookup[33] = palookup[51];
        palookup[23] = palookup[51];
        palookup[8] = palookup[54];
    }
}
