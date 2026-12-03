/* ROM 0x0C1A04: dispatch animation sequence update on state change (+0x60 != +0x68) and latch +0x68. */
#include "bb_auto.h"

/* Shared body for ROM 0x0C1A1E/0C1A34/0C1A4A/0C1A64/0C1A7A/0C1A90/0C1AA6: set anim +0x26/+0x2A and reset +0x2E. */
static void set_anim_seq(const f3mem_t *m, f3regs_t *r, uint32_t seq)
{
    uint32_t a6 = r->a[6];

    wr32(m, a6 + 0x26u, seq);
    wr32(m, a6 + 0x2Au, seq);
    wr16(m, a6 + 0x2Eu, 0u);
    r->a[7] += 4u;
}

/* ROM 0x0C1A1E: animation sequence 0x0C1438 (states 0, 2). */
static void h_0C1A1E(const f3mem_t *m, f3regs_t *r) { set_anim_seq(m, r, 0x000C1438u); }

/* ROM 0x0C1A34: animation sequence 0x0C1418 (state 1). */
static void h_0C1A34(const f3mem_t *m, f3regs_t *r) { set_anim_seq(m, r, 0x000C1418u); }

/* ROM 0x0C1A4A: animation sequence 0x0C1428 (state 3). */
static void h_0C1A4A(const f3mem_t *m, f3regs_t *r) { set_anim_seq(m, r, 0x000C1428u); }

/* ROM 0x0C1A60: no-op animation handler (state 5). */
static void h_0C1A60(const f3mem_t *m, f3regs_t *r) { (void)m; r->a[7] += 4u; }

/* ROM 0x0C1A62: no-op animation handler (state 6). */
static void h_0C1A62(const f3mem_t *m, f3regs_t *r) { (void)m; r->a[7] += 4u; }

/* ROM 0x0C1A64: animation sequence 0x0C1410 (state 7). */
static void h_0C1A64(const f3mem_t *m, f3regs_t *r) { set_anim_seq(m, r, 0x000C1410u); }

/* ROM 0x0C1A7A: animation sequence 0x0C1410 (state 8). */
static void h_0C1A7A(const f3mem_t *m, f3regs_t *r) { set_anim_seq(m, r, 0x000C1410u); }

/* ROM 0x0C1A90: animation sequence 0x0C1418 (state 9). */
static void h_0C1A90(const f3mem_t *m, f3regs_t *r) { set_anim_seq(m, r, 0x000C1418u); }

/* ROM 0x0C1AA6: animation sequence 0x0C14F4 (state 10). */
static void h_0C1AA6(const f3mem_t *m, f3regs_t *r) { set_anim_seq(m, r, 0x000C14F4u); }

int Bb_0C1A04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t state = rd8(m, a6 + 0x60u);

    r->d[0] = (uint32_t)state;                 /* 0x0C1A04-0x0C1A06 moveq #0,d0 ; move.b $60(a6),d0 */
    if (state != rd8(m, a6 + 0x68u)) {         /* 0x0C1A0A-0x0C1A0E cmp.b $68(a6),d0 ; beq */
        push_long(m, r, 0x000C1A16u);          /* 0x0C1A10 jsr ([$0C19D8,pc,d0.w*4]) */
        switch (state) {
        case 0u: case 2u: h_0C1A1E(m, r); break;
        case 1u:          h_0C1A34(m, r); break;
        case 3u:          h_0C1A4A(m, r); break;
        case 5u:          h_0C1A60(m, r); break;
        case 6u:          h_0C1A62(m, r); break;
        case 7u:          h_0C1A64(m, r); break;
        case 8u:          h_0C1A7A(m, r); break;
        case 9u:          h_0C1A90(m, r); break;
        case 10u:         h_0C1AA6(m, r); break;
        default: return -1; /* 0x0C1A04 self-entry 4 or out-of-range (no capture reaches it yet, not counted) */
        }
        wr8(m, a6 + 0x68u, rd8(m, a6 + 0x60u)); /* 0x0C1A16 move.b $60(a6),$68(a6) */
    }
    r->a[7] += 4u;                             /* 0x0C1A1C rts */
    return 0;
}
