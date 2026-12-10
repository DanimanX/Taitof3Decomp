/* ROM 0x0872D6: initialize an enemy's flight and run its first movement and collision tick. */
#include "gl_auto.h"

int Gl_0872D6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    const uint32_t globals = r->a[5];
    uint16_t health;
    uint16_t flash;
    uint16_t damage;
    uint16_t x;
    uint16_t y;

    /* 0x0872D6 0x0872DC 0x0872E2 0x0872E8 0x0872EC */
    wr16(m, object + 0x36u, 0x23u);
    wr16(m, object + 0x46u, 0x22u);
    r->d[0] = 0x800u;
    wr32(m, object + 0x28u, r->d[0]);
    wr32(m, object + 0x2Cu, r->d[0]);
    /* 0x0872F0 0x0872F4 0x0872F8 0x0872FC 0x087300 0x087304 0x087306 0x087308 */
    wr16(m, object + 0x68u, rd16(m, globals - 0x7F0Au) & 0x3FFu);
    wr8(m, object + 0x64u, 0u);
    r->d[0] = set_word(r->d[0], (rd16(m, globals - 0x5CF0u) >> 3) + 2u);
    wr16(m, object + 0x62u, (uint16_t)r->d[0]);
    /* 0x08730C 0x087314 0x087318 0x08731A 0x08731E 0x087322 */
    wr32(m, object + 4u, 0x08733Eu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0x40 + ((int8_t)rd8(m, globals - 0x7F0Au) >> 4));
    r->d[1] = set_word(r->d[1], 0x380u);
    push_long(m, r, 0x087328u);
    if (Gl_04B638(m, r))
        return -1;

    /* 0x087328 0x08732E 0x087332 0x087338 0x08733E 0x087342 */
    wr32(m, object + 0x18u, r->d[0]);
    wr32(m, object + 0x1Cu, r->d[1]);
    wr32(m, object + 0x20u, 0);
    wr16(m, object + 0x6Au, 0x100u);
    wr16(m, object + 0x60u, 11u);

    /* 0x087638 0x08763E 0x087642 0x087646 0x08764A 0x08764E */
    wr32(m, object + 8u, rd32(m, object + 8u) + rd32(m, object + 0x18u));
    wr32(m, object + 12u, rd32(m, object + 12u) + rd32(m, object + 0x1Cu));
    r->d[0] = set_word(r->d[0], rd16(m, object + 0x6Au));
    r->d[1] = rd32(m, object + 0x1Cu);
    wr16(m, object + 0x68u, (rd16(m, object + 0x68u) + r->d[0]) & 0x3FFu);

    /* 0x087654 0x087658 0x08765A 0x08765E 0x087662 */
    if (!rd8(m, object + 0x64u))
        wr8(m, object + 0x64u, rd8(m, globals - 0x34EFu) ? 0u : 0xFFu);
    push_long(m, r, 0x087668u);
    if (Gl_025632(m, r))
        return -1;
    /* 0x087668 0x08766A 0x08766C 0x087670 0x087674 0x087678 0x08767C 0x08767E */
    damage = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], damage);
    if (damage) {
        damage &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], damage);
        health = rd16(m, object + 0x36u) - damage;
        wr16(m, object + 0x36u, health);
        if (health & 0x8000u) {
            /* 0x0876D6 (no capture reaches it yet, not counted) */
            return -1;
        }
        if (rd16(m, object + 0x3Au) & 0x8000u)
            wr16(m, object + 0x3Au, 1u);
    }
    /* 0x087684 0x087688 0x08768C 0x08768E 0x087692 0x087694 */
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u));
    flash = rd16(m, object + 0x3Au);
    if (!(flash & 0x8000u)) {
        wr16(m, object + 0x3Au, --flash);
        if (!(flash & 0x8000u))
            r->d[3] = 2u;
    }
    /* 0x087696 0x08769C 0x0876A2 0x0876A4 0x0876A8 0x0876AE */
    r->a[0] = 0x0C3BACu;
    r->d[0] = rd32(m, object + 8u);
    r->d[1] = rd32(m, object + 12u);
    r->d[5] = rd8(m, object + 0x68u);
    push_long(m, r, 0x0876AEu);
    if (Gl_02D784(m, r))
        return -1;
    wr16(m, object + 0x24u, (uint16_t)r->d[0]);
    wr16(m, object + 0x26u, (uint16_t)r->d[1]);

    /* 0x0876B4 0x0876B8 0x0876BC 0x0876C0 0x0876C2 0x0876C6 0x0876CA 0x0876CE */
    x = (uint16_t)(r->d[0] + 0x88u);
    r->d[0] = set_word(r->d[0], x);
    if (x <= 0x110u) {
        y = (uint16_t)(r->d[1] + 0xAAu);
        r->d[1] = set_word(r->d[1], y);
        if (y <= 0x164u)
            goto done;
    }
    /* 0x0876D0 0x0876D2 */
    wr16(m, object, 0u);
done:
    /* 0x0876D4 */
    r->a[7] += 4u;
    return 0;
}
