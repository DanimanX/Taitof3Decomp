/* ROM 0x09A304: scan the four 0x40-byte slots at A4+0x200 for a type byte == 2;
 * D0 = 0 on a match (A3 = matching slot), else D0 = 1 (A3 = A4+0x300). */
#include "gl_auto.h"

int Gl_09A304(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[4] + 0x200u;               /* 0x09A304 lea.l $200(a4),a3 */
    uint16_t c;

    r->d[0] = 0u;                                 /* 0x09A308 moveq #$0,d0 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x0003u;  /* 0x09A30A move.w #$3,d7 (word op) */

    for (;;) {
        if (rd8(m, a3) == 2u) {                   /* 0x09A30E cmpi.b #$2,(a3) */
            r->d[0] = 0u;                         /* 0x09A322 moveq #$0,d0 (beq taken) */
            r->a[3] = a3;
            r->a[7] = sp + 4u;                    /* 0x09A324 rts */
            return 0;
        }
        /* 0x09A314 addq.w #1,d0 : low word only */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 1u);
        a3 += 0x40u;                              /* 0x09A316 lea.l $40(a3),a3 */
        /* 0x09A31A dbra d7 : decrements the LOW WORD only, exits when it is -1 */
        c = (uint16_t)((uint16_t)r->d[7] - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | c;
        if (c != 0xFFFFu) continue;               /* branch back to 0x09A30E */
        break;
    }

    r->d[0] = 1u;                                 /* 0x09A31E moveq #$1,d0 */
    r->a[3] = a3;
    r->a[7] = sp + 4u;                            /* 0x09A320 rts */
    return 0;
}
