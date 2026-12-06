/* ROM 0x0D6AD6: reverse facing at a wall and clear the vertical velocity.
 * Fixed (stack compare): missing movem.l d0,-(a7) at entry / (a7)+ at exit
 */
/* Stack fix: push/pop the movem.l d0,-(a7) frame at 0x0D6AD6 / 0x0D6B18. */
#include "bb_auto.h"

int Bb_0D6AD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t object = r->a[6];
    uint8_t facing = rd8(m, object + 0x60u);       /* 0x0D6ADA–0x0D6ADC */
    uint8_t wall = rd8(m, object + 1u);

    push_movem(m, r, 0x0001u);                   /* 0x0D6AD6 movem.l d0,-(a7) */
    if (facing == 0u) {                          /* 0x0D6AE0–0x0D6AE2 */
        if (wall & 4u) {                         /* 0x0D6AE4–0x0D6AEA */
            wr8(m, object + 0x60u, 1u);          /* 0x0D6AEC */
            wr32(m, object + 0x40u, 0u);         /* 0x0D6AF2 */
            wr8(m, object + 0x52u, (uint8_t)rd16(m, 0x0D6AD2u)); /* 0x0D6AF6–0x0D6AFE */
        }
    } else if (wall & 8u) {                      /* 0x0D6B00–0x0D6B06 */
        wr8(m, object + 0x60u, 0u);              /* 0x0D6B08 */
        wr32(m, object + 0x40u, 0u);             /* 0x0D6B0C */
        wr8(m, object + 0x52u, (uint8_t)rd16(m, 0x0D6AD2u + facing * 2u)); /* 0x0D6B10–0x0D6B14 */
    }
    r->d[0] = rd32(m, sp - 4u);                  /* 0x0D6B18 movem.l (a7)+,d0 */
    r->a[7] = sp;                                /* 0x0D6B1C */
    r->a[7] += 4u;                               /* 0x0D6B1C rts */
    return 0;
}
