/* ROM 0x09A67E: run intro input/task tick (0x09A6C2) and advance state A5+0x30EC to 0x09A692 once A5+0x30CF != 0. */
#include "pb_auto.h"

/* ROM 0x09A6C2: poll player confirmation flags (Pb_098920) when A5+0x30FD != 0, then tick coroutine tasks (Pb_08A6C0). */
static int sub_09A6C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 + 0x30FDu) != 0u) {               /* 0x09A6C2..0x09A6C6 tst.b $30fd(a5) ; beq.b $9a6ce */
        push_long(m, r, 0x0009A6CEu);               /* 0x09A6C8 jsr $98920.l */
        if ((rc = Pb_098920(m, r)) < 0) {
            return rc;
        }
    }

    push_long(m, r, 0x0009A6D4u);                   /* 0x09A6CE jsr $8a6c0.l */
    if ((rc = Pb_08A6C0(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 4u;                                  /* 0x09A6D4 rts */
    return 0;
}

int Pb_09A67E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009A682u);                   /* 0x09A67E bsr.w $9a6c2 */
    if ((rc = sub_09A6C2(m, r)) < 0) {
        return rc;
    }

    if (rd8(m, a5 + 0x30CFu) == 0u) {               /* 0x09A682..0x09A686 tst.b $30cf(a5) ; beq.b $9a674 */
        wr32(m, a5 + 0x30ECu, 0x0009A67Eu);         /* 0x09A674 move.l #$9a67e, $30ec(a5) */
        r->a[7] += 4u;                              /* 0x09A67C rts */
        return 0;
    }

    wr32(m, a5 + 0x30ECu, 0x0009A692u);             /* 0x09A688 move.l #$9a692, $30ec(a5) */
    r->a[7] += 4u;                                  /* 0x09A690 rts */
    return 0;
}
