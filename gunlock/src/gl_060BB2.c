/* ROM 0x060BB2: advance eight part timers and flag parts that reach their activation phase. */
#include "gl_auto.h"
#include <stdbool.h>

int Gl_060BB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    /* 0x060BB2–0x060BC2: select the active phase after decrementing its timer. */
    uint16_t timer = rd16(m, obj + 0xB8u);
    if ((int16_t)timer >= 0) {
        --timer;
        wr16(m, obj + 0xB8u, timer);
    }
    bool active = (int16_t)timer >= 0;
    /* 0x060BC6 / 0x060D18: first part of the eight-entry array. */
    r->a[2] = obj + 0x160u;
    if (active) {
        /* 0x060BCA clr.w; 0x060BD0 moveq */
        wr16(m, r->a[2] + 0xEu, 0u);
        r->d[6] = 0u;
    }
    /* 0x060BCE / 0x060D1C moveq; 0x060C46 / 0x060D36 dbra */
    for (r->d[7] = 7u; (uint16_t)r->d[7] != 0xFFFFu; r->d[7] = (uint16_t)(r->d[7] - 1u)) {
        uint32_t part = r->a[2];
        uint16_t phase = rd16(m, part + 0x1Cu);
        if (active) {
            /* 0x060BD2–0x060BDA / 0x060BFE: select the activation phase. */
            if (phase == 0x20u ||
                (phase == 0x68u && (int16_t)(rd16(m, a5 - 0x5CF0u) - 0xCu) >= 0)) {
                /* 0x060BE2–0x060BFA / 0x060C06–0x060C1C: inspect the selected health word. */
                r->d[2] = 2u * rd16(m, part + 8u) & 6u;
                r->a[1] = part + 0x14u + r->d[2];
                if ((int16_t)rd16(m, r->a[1]) < 0)
                    wr16(m, part + 0xEu, 0u);
                else if (rd8(m, a5 - 0x34EFu) != 0u)
                    /* 0x060C22–0x060C28: flag a ready part when the player is active. */
                    wr8(m, part + 0xFu, 1u);
            }
            /* 0x060C2E–0x060C3A: wrap the phase when it passes below 0x20. */
            --phase;
            wr16(m, part + 0x1Cu, phase);
            if ((int16_t)(phase - 0x20u) < 0)
                wr16(m, part + 0x1Cu, 0xA0u);
        } else {
            /* 0x060D1E–0x060D2E: advance only phases in the inactive window. */
            if ((int16_t)phase <= 0x63 && (int16_t)(phase - 0x40u) >= 0)
                wr16(m, part + 0x1Cu, phase - 1u);
        }
        /* 0x060C40 / 0x060D32: advance to the next part. */
        r->a[2] += 0x20u;
    }
    /* 0x060C4A / 0x060D3A rts */
    r->a[7] += 4u;
    return 0;
}
