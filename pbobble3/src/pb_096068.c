/* ROM 0x096068: add base scroll/camera offsets A5+0x3040/0x3044 to A5+0x3048..0x3054 and store into A5-0x660..-0x648. */
#include "pb_auto.h"

int Pb_096068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 + 0x3040u);        /* 0x096068 move.l $3040(a5), d0 */
    uint32_t d1 = rd32(m, a5 + 0x3044u);        /* 0x09606C move.l $3044(a5), d1 */
    uint32_t d2 = rd32(m, a5 + 0x3048u);        /* 0x096070 move.l $3048(a5), d2 */
    uint32_t d3 = rd32(m, a5 + 0x304Cu);        /* 0x096074 move.l $304c(a5), d3 */

    d2 += d0;                                   /* 0x096078 add.l d0, d2 */
    d3 += d1;                                   /* 0x09607A add.l d1, d3 */
    wr32(m, a5 - 0x0650u, d2);                  /* 0x09607C move.l d2, -$650(a5) */
    wr32(m, a5 - 0x0648u, d3);                  /* 0x096080 move.l d3, -$648(a5) */

    d2 = rd32(m, a5 + 0x3050u);                 /* 0x096084 move.l $3050(a5), d2 */
    d3 = rd32(m, a5 + 0x3054u);                 /* 0x096088 move.l $3054(a5), d3 */
    d2 += d0;                                   /* 0x09608C add.l d0, d2 */
    d3 += d1;                                   /* 0x09608E add.l d1, d3 */
    wr32(m, a5 - 0x0660u, d2);                  /* 0x096090 move.l d2, -$660(a5) */
    wr32(m, a5 - 0x0658u, d3);                  /* 0x096094 move.l d3, -$658(a5) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;                              /* 0x096098 rts */
    return 0;
}
