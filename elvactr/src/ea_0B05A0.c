/* ROM 0x0B05A0: spawn burst for the object at A4. When the "spawned" flag
 * A5-0x60B6 is clear it clears the child's on-screen word, primes the spawn
 * parameters (A5-0x60C0..) and spawns two children of type 0x37 and 0x38 via
 * 0x00393C, then re-arms A4 with handler 0x3FD8. When the flag is set it just
 * reloads the script pointer A4+0x1C from the 0x0B0626 table. Both ends jump
 * into the shared handler dispatch 0x3FD8 -> ([$10,A4]) -> ([$14,A4]) ->
 * ([$18,A4]) -> 0x3FEA (physics 0x3FF4 + re-arm 0x3FB6). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static uint32_t s16(uint16_t w)
{
    return (uint32_t)(int32_t)(int16_t)w;
}

static void h_3A4A(const f3mem_t *m, f3regs_t *r);
static int h_3FD8(const f3mem_t *m, f3regs_t *r);

int Ea_0B05A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x0B05A0 tst.w -$60b6(a5) ; bne.b $b0606 */
    if (rd16(m, a5 - 0x60B6u) != 0u) {
        /* 0x0B0606: reload the script pointer from the 0x0B0626 table */
        uint32_t d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x60CAu);

        d0 = rd32(m, 0x000B0626u + s16((uint16_t)d0) * 4u); /* 0x0B060A */
        wr32(m, a4 + 0x1Cu, d0);                 /* 0x0B0612 */
        wr32(m, a4 + 0x20u, a4 + 0x34u);         /* 0x0B0616/0x0B061A */
        wr16(m, a4 + 0x44u, 0u);                 /* 0x0B061E clr.w $44(a4) */
        return Ea_003FD8(m, r);                     /* 0x0B0622 jmp $3fd8.w */
    }

    /* 0x0B05A6 move.l $4(a4),d0 ; beq ; 0x0B05AE clr.w $10(a0) */
    {
        uint32_t a0 = rd32(m, a4 + 0x04u);

        r->d[0] = a0;
        if (a0 != 0u) {
            r->a[0] = a0;
            wr16(m, a0 + 0x10u, 0u);
        }
    }
    /* 0x0B05B2..0x0B05CA: spawn parameters for the type 0x37 child */
    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x5Cu));
    r->d[0] = wset(r->d[0], (uint16_t)(rd16(m, a4 + 0x46u) + 0x10u));
    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));
    wr16(m, a5 - 0x60C2u, 0x0037u);
    push_long(m, r, 0x000B05D6u);
    if (Ea_00393C(m, r) < 0)                     /* 0x0B05D0 jsr $393c.l */
        return -1;
    /* 0x0B05D6..0x0B05EE: same for the type 0x38 child */
    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x5Cu));
    r->d[0] = wset(r->d[0], (uint16_t)(rd16(m, a4 + 0x46u) + 0x10u));
    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));
    wr16(m, a5 - 0x60C2u, 0x0038u);
    push_long(m, r, 0x000B05FAu);
    if (Ea_00393C(m, r) < 0)                     /* 0x0B05F4 jsr $393c.l */
        return -1;

    wr32(m, a4 + 0x0Cu, 0x00003FD8u);            /* 0x0B05FA move.l #$3fd8,$c(a4) */
    return Ea_003FD8(m, r);                         /* 0x0B0602 jmp $3fd8.w */
}
