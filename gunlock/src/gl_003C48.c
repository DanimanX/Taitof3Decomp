/* ROM 0x003C48: Read and validate the EEPROM signature, checksum and game settings. */
#include "gl_auto.h"

/* 0x001D58 (no capture reaches it yet, not counted) */
static void inline_text(const f3mem_t *m, f3regs_t *r, uint32_t start)
{
    push_long(m, r, start);
    r->a[1] = start; /* 0x001D58 */
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]++); /* 0x001D5A */
        r->d[1] = (r->d[1] & ~255u) | ch;
        if (!ch) break; /* 0x001D5C */
        wr16(m, r->a[0], r->d[1]); /* 0x001D5E */
        r->a[0] += 128; /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1]+1) & ~1u; /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]); /* 0x001D6E */
    r->a[7] += 4; /* 0x001D70 */
}

/* 0x003E1A (no capture reaches it yet, not counted) */
static int test_switch(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x200); /* 0x003E1A */
    inline_text(m,r,0x003E24); /* 0x003E1E */
    /* DATA 0x003E24-0x003E35: PUSH TEST SWITCH */
    do {
        wr16(m,0x4A0000,0); /* 0x003E36 */
        if (!m->eeprom) return -1;
        if (!(rd8(m,0x4A0000)&8)) break; /* 0x003E3C, 0x003E44 */
        if (!(rd8(m,0x4A0001)&2)) break; /* 0x003E46, 0x003E4E */
        return -1; /* needs live switch input */
    } while (0);
    push_long(m,r,0x003E54); /* 0x003E50 */
    return -1; /* 0x00273A unavailable */
}

/* 0x003E54 (no capture reaches it yet, not counted) */
static inline int after_switch(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1],0x200); /* 0x003E54 */
    r->a[0] = 0x61C428; /* 0x003E58 */
    inline_text(m,r,0x003E64); /* 0x003E5E */
    /* DATA 0x003E64-0x003E71: WAIT A MOMENT */
    wr8(m,r->a[5]-0x5D54,255); /* 0x003E72 */
    r->a[7] += 4; /* 0x003E76 */
    return 0;
}

int Gl_003C48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t b = r->a[5], p = b-0x5D3E;
    wr8(m,b-0x5D54,0); /* 0x003C48 */
    push_long(m,r,0x003C50); /* 0x003C4C */
    /* 0x003EBE..0x003F56 read and unpack through Gl_003EBE and Gl_003EDA. */
    if (Gl_003EBE(m,r)<0) return -1;
    r->d[0] = rd32(m,0x003C28); /* 0x003C50 */
    if (r->d[0]!=rd32(m,p)) goto defaults; /* 0x003C54, 0x003C58 */
    r->d[0] = (r->d[0]&~255u)|rd8(m,0x003C2C); /* 0x003C5C */
    if ((uint8_t)r->d[0]!=rd8(m,p+4)) goto defaults; /* 0x003C60, 0x003C64 */
    r->d[1] = 14; /* 0x003C68 */
    r->a[0] = p; /* 0x003C6A */
    r->d[0] = 0; /* 0x003C6E */
    do {
        r->d[0] = (uint16_t)(r->d[0]+rd16(m,r->a[0])); /* 0x003C70 */
        r->a[0] += 2;
        r->d[1] = (uint16_t)(r->d[1]-1); /* 0x003C72 */
    } while (r->d[1]!=65535);
    if (r->d[0]!=rd16(m,p+30)) goto bad; /* 0x003C76, 0x003C7A */
    r->d[0] = (r->d[0]&~255u)|rd8(m,0xFFFFF); /* 0x003C7E */
    if ((uint8_t)r->d[0]!=rd8(m,p+5)) goto bad; /* 0x003C84, 0x003C88 */
    r->d[0] = rd32(m,0x003C2E); /* 0x003C8C */
    if (r->d[0]!=rd32(m,p+6)) goto revision; /* 0x003C90, 0x003C94 */
    r->d[0] = set_word(r->d[0],rd16(m,0x5B1C)); /* 0x003C98 */
    if ((uint16_t)r->d[0]!=rd16(m,p+18)) goto update; /* 0x003C9E, 0x003CA2 */
    if (rd8(m,p-17)>7) goto bad; /* 0x003CA6, 0x003CAC */
    for (unsigned i=1;i<=6;i++) /* 0x003CB0..0x003CE8 */
        if (rd8(m,p-i)>7) goto bad;
    r->d[0] = (r->d[0]&~255u)|(uint8_t)(rd8(m,p-16)-2); /* 0x003CEC, 0x003CF0 */
    if ((uint8_t)r->d[0]>3 || rd8(m,p-15)>3 || rd8(m,p-13)>1) goto bad; /* 0x003CF2..0x003D0A */
    for (unsigned i=0;i<4;i++) { /* 0x003D0E..0x003D4C */
        if (i==2 && rd16(m,0xFFFFE)==2) {
            uint8_t v = rd8(m,p-10); /* 0x003D52 */
            r->d[0] = (r->d[0]&~255u)|v;
            if (v>=rd8(m,p-12) || (v && rd8(m,p-11)!=1)) goto bad; /* 0x003D56..0x003D68 */
            break;
        }
        r->d[0] = (r->d[0]&~255u)|(uint8_t)(rd8(m,p-12+i)-1);
        if ((uint8_t)r->d[0] > (i%2 ? 5 : 3)) goto bad;
    }
    r->a[7] += 4; /* 0x003D50, 0x003D6C */
    return 0;

bad:
    wr8(m,p-19,1); /* 0x003D6E */
    push_long(m,r,0x003D78); /* 0x003D74 */
    r->pc = 0x002678;
    return -1;
revision:
    push_long(m,r,0x003DB2); /* 0x003DAE */
    r->pc = 0x002678;
    return -1;
defaults:
    r->d[7] = 15; /* 0x003E78 */
    r->a[0] = 0x003C28; /* 0x003E7A */
    r->a[1] = p; /* 0x003E7E */
    do {
        wr16(m,r->a[1],rd16(m,r->a[0])); /* 0x003E82 */
        r->a[0]+=2;
        r->a[1]+=2;
        r->d[7]=(uint16_t)(r->d[7]-1); /* 0x003E84 */
    } while (r->d[7]!=65535);
    push_long(m,r,0x003E8C); /* 0x003E88 */
    if (Gl_003EDA(m,r)<0) return -1;
    if (rd16(m,0xFFFFE)==2) wr8(m,p-10,0); /* 0x003E8C..0x003E96 */
    if (rd16(m,0xFFFFE)==3) wr8(m,p-9,2); /* 0x003E9A..0x003EA4 */
    wr8(m,p+5,rd8(m,0xFFFFF)); /* 0x003EAA */
update:
    wr16(m,p+18,rd16(m,0x5B1C)); /* 0x003EB2, 0x003E0E */
    r->pc = 0x003F88; /* 0x003EBA, 0x003E16 */
    return -1;
}

/* Diagnostic continuations after 0x002678 (no capture reaches it yet, not counted). */
static inline int diagnostic(const f3mem_t *m, f3regs_t *r, int revision)
{
    uint32_t b = r->a[5];
    push_long(m,r,revision ? 0x003DB6 : 0x003D7C); /* 0x003D78, 0x003DB2 */
    if (Gl_000D06(m,r)<0) return -1;
    if (!revision) {
        r->d[1] = set_word(r->d[1],0x200); /* 0x003D7C */
        r->a[0] = 0x61C2AA; /* 0x003D80 */
        inline_text(m,r,0x003D8C); /* 0x003D86 */
        /* DATA 0x003D8C-0x003D9F: BACKUP DATA FAILED */
        r->a[0] = 0x61C326; /* 0x003DA0 */
        push_long(m,r,0x003DAA); /* 0x003DA6 */
        if (test_switch(m,r)<0) return -1;
        r->pc = 0x003E78; /* 0x003DAA */
    } else {
        r->a[0] = 0x61C328; /* 0x003DB6 */
        push_long(m,r,0x003DC0); /* 0x003DBC */
        if (test_switch(m,r)<0) return -1;
        wr32(m,b-0x5D38,rd32(m,0x003C2E)); /* 0x003DC0 */
        wr16(m,b-0x5D2C,rd16(m,0x5B1C)); /* 0x003DC6 */
        static const unsigned off[]={17,16,15,13,6,5,4,3,2,1};
        for (unsigned i=0;i<10;i++) /* 0x003DCE..0x003E04 */
            wr8(m,b-0x5D3E - off[i],rd8(m,0x003C3C+i));
        r->pc = 0x003F88; /* 0x003E0A */
    }
    return -1;
}
