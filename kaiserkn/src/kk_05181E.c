/* ROM 0x05181E: draw debug menu entry list at 0x4161A6 via 0x051984 until negative sentinel, then tail-jump to 0x0515CC. */
#include "kk_auto.h"

int Kk_05181E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x05181E  lea.l $4161a6.l, a1 */
    r->a[1] = 0x004161A6u;

    do {
        /* 0x051824  move.w #$a, $630c(a5) */
        wr16(m, a5 + 0x630Cu, 0x000Au);
        /* 0x05182A  move.w $2(a1), $630e(a5) */
        wr16(m, a5 + 0x630Eu, rd16(m, r->a[1] + 2u));
        /* 0x051830  move.w #$0, $6310(a5) */
        wr16(m, a5 + 0x6310u, 0x0000u);
        /* 0x051836  move.b #$4, $6312(a5) */
        wr8(m, a5 + 0x6312u, 0x04u);
        /* 0x05183C  movea.l $4(a1), a0 */
        r->a[0] = rd32(m, r->a[1] + 4u);
        /* 0x051840  jsr $51984.l */
        push_long(m, r, 0x00051846u);
        r->pc = 0x00051984u;
        if (Kk_051984(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee (not from here: $6310(a5) is 0) */
        /* 0x051846  adda.w #$10, a1 */
        r->a[1] += 16u;
        /* 0x05184A  tst.l (a1) ; 0x05184C  bpl.b $51824 */
    } while ((int32_t)rd32(m, r->a[1]) >= 0);

    /* 0x05184E  jmp $515cc.l */
    r->pc = 0x000515CCu;
    return 0;
}
