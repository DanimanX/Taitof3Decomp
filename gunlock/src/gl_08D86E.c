/* ROM 0x08D86E: Compute linked component positions and release invalidated objects. */
#include "gl_auto.h"

/* ROM 0x009E4E: Read the first signed trigonometric table. */
/* ROM 0x009E5E: Read the second signed trigonometric table. */
static int angle_lookup(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    r->a[0] = table; /* 0x009E4E / 0x009E5E */
    unsigned angle = r->d[0] & 0xFFu; /* 0x009E52 / 0x009E62 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, table + angle * 2u);
    /* 0x009E56 / 0x009E66 move.w, 0x009E5A / 0x009E6A ext.l */
    r->a[7] += 4u; /* 0x009E5C / 0x009E6C */
    return 0;
}

/* Use signed word multiplication even when the destination held a long. */
static uint32_t scaled_angle(const f3mem_t *m, f3regs_t *r, uint32_t table,
                             uint32_t return_pc, uint32_t scale, unsigned shift)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);
    push_long(m, r, return_pc);
    angle_lookup(m, r, table);
    int32_t product = (int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)scale;
    return (uint32_t)(product >> shift);
}

int Gl_08D86E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];

    /* 0x08D86E–0x08D892: vertical coordinate and horizontal radius. */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, obj + 0x204u);
    uint16_t radius = rd16(m, obj + 0x18Cu);
    r->d[0] = scaled_angle(m, r, 0x9EF6u, 0x08D87Au, radius, 6);
    wr32(m, obj + 0x74u, r->d[0]);
    r->d[0] = scaled_angle(m, r, 0x9F76u, 0x08D88Cu, radius, 6);
    r->d[2] = r->d[0];

    /* 0x08D894–0x08D8C4: first component in the horizontal plane. */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, obj + 0x200u);
    r->d[0] = scaled_angle(m, r, 0x9F76u, 0x08D8A0u, r->d[2], 14) - 0x1E00u;
    wr32(m, obj + 0x6Cu, r->d[0]);
    r->d[0] = scaled_angle(m, r, 0x9EF6u, 0x08D8B8u, r->d[2], 14) + 0x2800u;
    wr32(m, obj + 0x70u, r->d[0]);

    /* 0x08D8C8–0x08D8F0: second radius and its relative vertical coordinate. */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, obj + 0x206u);
    radius = rd16(m, obj + 0x190u);
    r->d[0] = scaled_angle(m, r, 0x9EF6u, 0x08D8D4u, radius, 6) + rd32(m, obj + 0x74u);
    wr32(m, obj + 0x80u, r->d[0]);
    r->d[0] = scaled_angle(m, r, 0x9F76u, 0x08D8EAu, radius, 6);
    r->d[2] = r->d[0];

    /* 0x08D8F2–0x08D91E: second component relative to the first. */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, obj + 0x202u);
    r->d[0] = scaled_angle(m, r, 0x9F76u, 0x08D8FEu, r->d[2], 14) + rd32(m, obj + 0x6Cu);
    wr32(m, obj + 0x78u, r->d[0]);
    r->d[0] = scaled_angle(m, r, 0x9EF6u, 0x08D914u, r->d[2], 14) + rd32(m, obj + 0x70u);
    wr32(m, obj + 0x7Cu, r->d[0]);

    /* 0x08D922–0x08D9BA: release four children according to state and flags. */
    for (unsigned i = 0; i < 4u; ++i) {
        uint32_t slot = obj + 0x13Cu + i * 4u;
        if ((int16_t)rd16(m, obj + 0x22Eu) < 4 && (rd8(m, obj + 0x23Fu) & (1u << i)) != 0)
            continue;
        uint32_t child = rd32(m, slot);
        if ((int32_t)child >= 0) {
            wr8(m, child + 0x43u, 1);
            wr32(m, slot, 0xFFFFFFFFu);
        }
    }

    /* 0x08D9C2–0x08DA04: the fifth child has a separate release rule. */
    uint32_t child = rd32(m, obj + 0x14Cu);
    if ((int32_t)child >= 0) {
        int release = (int16_t)rd16(m, obj + 0x22Eu) >= 4; /* 0x08D9C8 / 0x08D9CE */
        if (!release) {
            uint16_t flags = rd16(m, obj + 0x23Eu) & 0xFF0Fu;
            r->d[0] = set_word(r->d[0], flags); /* 0x08D9D0 / 0x08D9D4 */
            unsigned enabled = flags & 0xFu;
            release = enabled == 1u || enabled == 2u || enabled == 4u || enabled == 8u;
            /* 0x08D9D8–0x08D9EE */
        }
        if (release) {
            if (rd16(m, child) == 0x6Du) /* 0x08D9F0 / 0x08D9F8 */
                wr8(m, child + 0x43u, 1); /* 0x08D9FA */
            wr32(m, obj + 0x14Cu, 0xFFFFFFFFu); /* 0x08DA04 */
        }
    }
    r->a[7] += 4u; /* 0x08DA0C */
    return 0;
}
