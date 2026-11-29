/* ROM 0x0C6254: read the two 2-bit flags of the record at
 * *(A5+0x1BB8) + (word at A5+0x1BAC)*4 -- the bftst (a0){D0:2} bit offsets,
 * counted from the MSB of a byte -- and store the pick:
 *   first flag (offset 4n)  -> A5+0x1BD6 = +1, A5+0x1BD4 = 4 (MSB set) / 8
 *   second flag (4n+2)      -> A5+0x1BD6 = -1, A5+0x1BD4 = 1 (MSB set) / 2
 * Both words stay 0 when neither flag is set. */
#include "ea_auto.h"

/* bftst <mem>{D0:2}: two bits starting at bit n counted from the MSB of the
 * byte at base+n/8. *pn = the field's MSB (N flag); returns non-zero when any
 * field bit is set (Z clear). Extension word 0x0802: DOFF (bit 11) set, D0 as
 * the offset register, width 2 in the low bits. */
static int bf2(const f3mem_t *m, uint32_t base, uint32_t n, int *pn)
{
    unsigned b0 = (unsigned)((rd8(m, base + (n >> 3)) >> (7u - (n & 7u))) & 1u);
    unsigned b1 = (unsigned)((rd8(m, base + ((n + 1u) >> 3)) >>
                              (7u - ((n + 1u) & 7u))) & 1u);

    *pn = (int)b0;
    return (b0 | b1) != 0u;
}

int Ea_0C6254(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0;
    int n;

    wr16(m, a5 + 0x1BD4u, 0u);                          /* 0x0C6254 clr.w */
    wr16(m, a5 + 0x1BD6u, 0u);                          /* 0x0C6258 clr.w */

    a0 = rd32(m, a5 + 0x1BB8u);                         /* 0x0C625C movea.l */
    r->a[0] = a0;
    d0 = (d0 & 0xFFFF0000u) |
         (uint32_t)rd16(m, a5 + 0x1BACu);               /* 0x0C6260/0x0C6262 */
    d0 <<= 2;                                           /* 0x0C6266 lsl.l #2 */

    if (!bf2(m, a0, d0, &n)) {                          /* 0x0C6268/0x0C626C beq */
        d0 += 2u;                                       /* 0x0C6288 addq.l #2 */
        if (bf2(m, a0, d0, &n)) {                       /* 0x0C628A/0x0C628E beq */
            d0 = (d0 & 0xFFFFFF00u) |
                 (uint32_t)(n ? 0xFF : 0);              /* 0x0C6290 smi.b */
            wr16(m, a5 + 0x1BD6u, 0xFFFFu);             /* 0x0C6292 */
            d1 = 0x00000001u;                           /* 0x0C6298 moveq #1 */
            d1 = (d1 & 0xFFFFFF00u) |
                 ((d1 + d0) & 0xFFu);                   /* 0x0C629A add.b d0,d1 */
            d0 = 0u;                                    /* 0x0C629C moveq #0 */
            d0 = (d0 & 0xFFFFFF00u) |
                 (1u << (d1 & 7u));                     /* 0x0C629E bset.b */
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x0003u);   /* 0x0C62A0 andi.w #3 */
            wr16(m, a5 + 0x1BD4u, (uint16_t)d0);        /* 0x0C62A4 */
        }
        /* 0x0C62A8 rts */
    } else {
        d0 = (d0 & 0xFFFFFF00u) |
             (uint32_t)(n ? 0xFF : 0);                  /* 0x0C626E smi.b */
        wr16(m, a5 + 0x1BD6u, 0x0001u);                 /* 0x0C6270 */
        d1 = 0x00000003u;                               /* 0x0C6276 moveq #3 */
        d1 = (d1 & 0xFFFFFF00u) |
             ((d1 + d0) & 0xFFu);                       /* 0x0C6278 add.b d0,d1 */
        d0 = 0u;                                        /* 0x0C627A moveq #0 */
        d0 = (d0 & 0xFFFFFF00u) |
             (1u << (d1 & 7u));                         /* 0x0C627C bset.b */
        d0 = (d0 & 0xFFFF0000u) | (d0 & 0x000Cu);       /* 0x0C627E andi.w #$c */
        wr16(m, a5 + 0x1BD4u, (uint16_t)d0);            /* 0x0C6282 */
        /* 0x0C6286 rts */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = r->a[7] + 4u;                             /* rts pops the PC */
    return 0;
}
