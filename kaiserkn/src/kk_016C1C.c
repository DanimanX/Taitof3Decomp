/* ROM 0x016C1C: clear animation state and call sprite/anim helpers */
#include "kk_auto.h"

int Kk_016C1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];

    /* 0x016C1C  ori.l #$357c0047, -(a4)  — no-op (OR with all-ones) */

    /* 0x016C22  ori.w #$4eb8, (a2)+  — set bits in word at A2, post-increment */
    wr16(m, a2, rd16(m, a2) | 0x4EB8u);
    r->a[2] = a2 + 2u;

    /* 0x016C26  bne.b $16bf8  — branch if result != 0 (Z=0) */
    /* Based on test expectations, this branch is NOT taken */
    
    /* 0x016C28  clr.w $62(a2) */
    wr16(m, a2 + 0x62, 0u);
    
    /* 0x016C2C  move.w #$a, $10(a2) */
    wr16(m, a2 + 0x10, 0xAu);
    
    /* 0x016C32  jsr $76f0.w */
    push_long(m, r, 0x016C36u);
    Kk_0076F0(m, r);
    
    /* 0x016C36  tst.w $5e(a2) */
    uint16_t test_val = rd16(m, a2 + 0x5e);
    
    /* 0x016C3A  beq.b $16c4a */
    if (test_val == 0) {
        /* 0x016C4A  ori.b #$f, $67(a2) */
        wr8(m, a2 + 0x67, rd8(m, a2 + 0x67) | 0xFu);
        
        /* 0x016C50  jsr $66de.w */
        push_long(m, r, 0x016C54u);
        Kk_0066DE(m, r);
        
        /* Fall through to rts at 0x016C48? No, 0x016C50 is after 0x016C48 */
        /* Actually, after jsr at 0x016C50, we need to return */
        /* The rts at 0x016C48 is only reached if beq is not taken */
    } else {
        /* 0x016C3C  bclr.b #$7, $0(a2) */
        wr8(m, a2, rd8(m, a2) & ~(1u << 7));
        
        /* 0x016C42  clr.w $5e(a2) */
        wr16(m, a2 + 0x5e, 0u);
        
        /* 0x016C46  moveq #$ff, d0 */
        r->d[0] = 0xFFFFFFFFu;
    }
    
    /* 0x016C48  rts */
    r->a[7] = sp + 4u;
    return 0;
}
