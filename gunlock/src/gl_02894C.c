/* ROM 0x02894C: reset the 0x18 one-word effect slots at 0x405458 to 0xFFFF,
 * then seed six tilemap rows with 0x2C50, stepping D0 by 0x80 each time. */
#include "gl_auto.h"

int Gl_02894C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0;

    a0 = a5 - 0x2BA8u;                             /* 0x02894C lea -$2ba8(a5),a0 */
    r->d[0] = 0xFFFFFFFFu;                         /* 0x028950 moveq #$ff,d0 */
    r->d[7] = 0x00000017u;                         /* 0x028952 moveq #$17,d7 */
    for (;;) {                                     /* 0x028954..0x02895A */
        wr16(m, a0, (uint16_t)r->d[0]);
        a0 += 0x18u;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((r->d[7] & 0xFFFFu) - 1u);
        if ((r->d[7] & 0xFFFFu) == 0xFFFFu) {
            break;
        }
    }

    r->d[1] = 0u;                                  /* 0x02895E moveq #$0,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4D40u;   /* 0x028960 move.w #$4d40,d0 */
    a0 = 0x0002897Cu;                              /* 0x028964 lea $2897c(pc),a0 */
    r->d[3] = 5u;                                  /* 0x028968 moveq #$5,d3 */
    for (;;) {                                     /* 0x02896A..0x028976 */
        r->a[0] = a0;
        push_long(m, r, 0x00028970u);              /* 0x02896A jsr $2c50 */
        if (Gl_002C50(m, r) < 0) {
            return -1;
        }
        a0 = r->a[0];                              /* the callee keeps A0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + 0x80u); /* 0x028970 */
        a0 += 2u;                                  /* 0x028974 addq.l #$2,a0 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) - 1u);
        if ((r->d[3] & 0xFFFFu) == 0xFFFFu) {      /* 0x028976 dbra d3 */
            break;
        }
    }

    r->a[0] = a0;
    r->a[7] = sp + 4u;                             /* 0x02897A rts */
    return 0;
}
