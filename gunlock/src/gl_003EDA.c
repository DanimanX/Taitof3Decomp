/* ROM 0x003EDA: unpack the saved EEPROM settings into runtime configuration bytes. */
#include "gl_auto.h"

int Gl_003EDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t flags = rd16(m, a5 - 0x5D34u);       /* 0x003EDA */
    r->d[7] = set_word(r->d[7], flags);

    wr8(m, a5 - 0x5D52u, (flags >> 2) & 1u);   /* 0x003EDE..0x003EE6 */
    wr8(m, a5 - 0x5D51u, (flags >> 15) & 1u);  /* 0x003EEA..0x003EF2 */
    wr8(m, a5 - 0x5D50u, (flags >> 14) & 1u);  /* 0x003EF6..0x003EFE */
    wr8(m, a5 - 0x5D4Cu, (flags >> 13) & 1u);  /* 0x003F02..0x003F0A */
    wr8(m, a5 - 0x5D4Fu, rd8(m, a5 - 0x5D2Au)); /* 0x003F0E */

    for (unsigned i = 0; i < 6; ++i)             /* 0x003F14..0x003F32 */
        wr8(m, a5 - 0x5D44u + i, rd8(m, a5 - 0x5D26u + i));

    wr8(m, a5 - 0x5D4Eu, rd8(m, a5 - 0x5D29u)); /* 0x003F38 */
    wr8(m, a5 - 0x5D4Du, rd8(m, a5 - 0x5D28u)); /* 0x003F3E */
    wr8(m, a5 - 0x5D4Bu, rd8(m, a5 - 0x5D27u)); /* 0x003F44 */

    uint8_t coinage = rd8(m, a5 - 0x5D32u);      /* 0x003F4A */
    wr8(m, a5 - 0x5D4Au, coinage >> 4);         /* 0x003F4E..0x003F56 */
    wr8(m, a5 - 0x5D49u, coinage & 0xFu);       /* 0x003F5A..0x003F5E */

    coinage = rd8(m, a5 - 0x5D31u);              /* 0x003F62 */
    r->d[0] = set_word(r->d[0], coinage >> 4);    /* 0x003F66..0x003F6A */
    wr8(m, a5 - 0x5D48u, (uint8_t)r->d[0]);     /* 0x003F6E */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (coinage & 0xFu); /* 0x003F72 */
    wr8(m, a5 - 0x5D47u, (uint8_t)r->d[1]);     /* 0x003F76 */
    wr8(m, a5 - 0x5D46u, rd8(m, a5 - 0x5D30u)); /* 0x003F7A */
    wr8(m, a5 - 0x5D45u, rd8(m, a5 - 0x5D2Fu)); /* 0x003F80 */
    r->a[7] += 4u;                               /* 0x003F86 */
    return 0;
}
