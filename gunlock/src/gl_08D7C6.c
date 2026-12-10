/* ROM 0x08D7C6: Advance the opening movement and install its final orientation. */
#include "gl_auto.h"

int Gl_08D7C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t stage = rd16(m, obj + 0x180u);
    if (stage == 3u) { /* 0x08D7C6 / 0x08D7CC */
        wr16(m, obj + 0x240u, rd16(m, obj + 0x240u) | 0xCu); /* 0x08D7EA */
    } else {
        uint16_t timer = rd16(m, obj + 0x182u); /* 0x08D7CE */
        if (timer == 0) { /* 0x08D7D2 */
            ++stage;
            wr16(m, obj + 0x180u, stage); /* 0x08D7D4 */
            r->d[0] = set_word(r->d[0], stage); /* 0x08D7D8 */
            timer = rd16(m, 0x08D866u + (uint32_t)((int16_t)stage * 2)); /* 0x08D7DC */
            wr16(m, obj + 0x182u, timer);
        }
        wr16(m, obj + 0x182u, (uint16_t)(timer - 1u)); /* 0x08D7E4 / 0x08D7E8 */
    }

    uint16_t frame = rd16(m, obj + 0x208u);
    if (frame != 0x5Au) { /* 0x08D7F0 / 0x08D7F6 */
        wr16(m, obj + 0x200u, (uint16_t)(rd16(m, obj + 0x200u) - 0x111u)); /* 0x08D7F8 */
        wr16(m, obj + 0x202u, (uint16_t)(rd16(m, obj + 0x202u) - 0x16u)); /* 0x08D7FE */
        wr16(m, obj + 0x204u, (uint16_t)(rd16(m, obj + 0x204u) + 0x71u)); /* 0x08D804 */
        wr16(m, obj + 0x206u, (uint16_t)(rd16(m, obj + 0x206u) + 0x2Du)); /* 0x08D80A */
        wr32(m, obj + 0x18Cu, rd32(m, obj + 0x18Cu) + 0x71C7u); /* 0x08D810 */
        wr32(m, obj + 0x190u, rd32(m, obj + 0x190u) + 0x5B05u); /* 0x08D818 */
        wr16(m, obj + 0x208u, (uint16_t)(frame + 1u)); /* 0x08D820 */
        r->a[7] += 4u; /* 0x08D824 */
        return 0;
    }

    wr16(m, obj + 0x200u, 0x6000u); /* 0x08D826 */
    wr16(m, obj + 0x202u, 0xB800u); /* 0x08D82C */
    wr16(m, obj + 0x204u, 0x2800u); /* 0x08D832 */
    wr16(m, obj + 0x206u, 0x1000u); /* 0x08D838 */
    wr32(m, obj + 0x18Cu, 0x380000u); /* 0x08D83E */
    wr32(m, obj + 0x190u, 0x380000u); /* 0x08D846 */
    wr16(m, obj + 0x240u, rd16(m, obj + 0x240u) | 3u); /* 0x08D84E */
    if (rd16(m, obj + 0x184u) != 3u) /* 0x08D854 / 0x08D85A */
        wr32(m, obj + 0x184u, rd32(m, obj + 0x184u) + 0x4000u); /* 0x08D85C */
    r->a[7] += 4u; /* 0x08D864 */
    return 0;
}
