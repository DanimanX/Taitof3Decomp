/* ROM 0x08A938: initialize a detached pod, set its flight path and run the first tick. */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: sign-extend a cosine or sine table entry. */
static void lookup_trig(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    /* 0x009E4E 0x009E52 0x009E56 0x009E5A 0x009E5C
     * 0x009E5E 0x009E62 0x009E66 0x009E6A 0x009E6C */
    r->a[0] = table;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, table + 2u * (uint8_t)r->d[0]);
    r->a[7] += 4u;
}

/* ROM 0x03A8EA: select the active player closest to the object. */
static int select_player(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t player1 = r->a[5] - 0x34ECu;
    const uint32_t player2 = r->a[5] - 0x33ECu;
    uint8_t active = rd8(m, r->a[5] - 0x34EEu);

    /* 0x03A8EA 0x03A8F0 0x03A8F4 0x03A8F6 0x03A8FA 0x03A8FC 0x03A900 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 12u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | active;
    r->a[1] = (active & 2u) ? player2 : player1;
    if ((active & 3u) == 3u) {
        /* 0x03A902 0x03A906 0x03A90C 0x03A912 0x03A914 0x03A918 0x03A91E 0x03A924 0x03A926 0x03A928 */
        uint32_t x = r->d[0];
        uint32_t y = r->d[1];
        push_long(m, r, y);
        push_long(m, r, x);
        r->d[2] = rd32(m, player1 + 8u);
        r->d[3] = rd32(m, player1 + 12u);
        push_long(m, r, 0x03A912u);
        if (Gl_00B7B6(m, r))
            return -1;
        r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
        r->d[0] = x;
        r->d[1] = y;
        r->a[7] += 8u;
        r->d[2] = rd32(m, player2 + 8u);
        r->d[3] = rd32(m, player2 + 12u);
        push_long(m, r, 0x03A924u);
        if (Gl_00B7B6(m, r))
            return -1;
        if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
            r->a[1] = player1;
        } else {
            r->a[1] = player2;
        }
    }
    /* 0x03A92A 0x03A92E 0x03A930 0x03A934 */
    r->a[7] += 4u;
    return 0;
}


int Gl_08A938(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    const uint32_t globals = r->a[5];
    const int16_t difficulty = (int16_t)rd16(m, globals - 0x5CF0u);
    const int track_player = (rd8(m, object + 0x41u) & 0x80u) != 0;
    const int32_t speed = (int32_t)(rd32(m, 0x08B1CCu + difficulty * 4) + 5u);
    const uint8_t angle = rd8(m, object + 0x42u);
    uint16_t damage;
    uint16_t flash;

    /* 0x08A938 0x08A93E 0x08A946 0x08A94E 0x08A954 0x08A95A 0x08A960 0x08A966 0x08A96C */
    wr16(m, object + 0x46u, 0x1Cu);
    wr32(m, object + 0x28u, 0x800u);
    wr32(m, object + 0x2Cu, 0x800u);
    wr16(m, object + 0x36u, 8u);
    wr8(m, object + 0x60u, 0xC0u);
    wr16(m, object + 0x62u, 0x18u);
    wr16(m, object + 0x64u, 0);
    wr16(m, object + 0x66u, 0);
    wr8(m, object + 0x38u, angle);
    /* 0x08A972 0x08A976 0x08A978 0x08A97C 0x08A980 0x08A982 */
    r->a[1] = 0x08B1CCu;
    r->d[1] = set_word(r->d[1], (uint16_t)difficulty);
    r->d[2] = (uint32_t)speed;
    wr16(m, object + 0x7Eu, (uint16_t)speed);

    /* 0x08A986 0x08A988 0x08A98C 0x08A992 0x08A996 */
    r->d[0] = angle;
    push_long(m, r, 0x08A992u);
    lookup_trig(m, r, 0x009EF6u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] / speed);
    wr32(m, object + 0x1Cu, r->d[0]);
    /* 0x08A99A 0x08A99C 0x08A9A0 0x08A9A6 0x08A9AA */
    r->d[0] = angle;
    push_long(m, r, 0x08A9A6u);
    lookup_trig(m, r, 0x009F76u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] / speed);
    wr32(m, object + 0x18u, r->d[0]);

    /* 0x08A9AE 0x08A9B4 0x08A9B8 0x08A9BC 0x08A9C2 0x08A9C6 */
    wr8(m, object + 0x6Cu, 0xC0u);
    wr32(m, object + 0x20u, 0);
    wr32(m, object + 0x10u, 0);
    wr16(m, object + 0x3Au, 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, object + 0x41u);
    if (track_player) {
        /* 0x08AB38 0x08AB40 0x08AB46 0x08AB4E 0x08AB54 0x08AB58 0x08AB5C */
        wr32(m, object + 4u, 0x08AB58u);
        wr32(m, object + 0x72u, 0);
        push_long(m, r, 0x08AB54u);
        if (select_player(m, r))
            return -1;
        wr32(m, object + 0x76u, r->a[1]);
    } else {
        /* 0x08A9CA 0x08A9D2 0x08A9D8 0x08A9DC */
        wr32(m, object + 4u, 0x08A9D8u);
    }
    wr16(m, object + 0x68u, 19u);

    /* 0x08A9DE 0x08A9E2 0x08A9E6 0x08A9EA 0x08A9EE /
     * 0x08AB5E 0x08AB62 0x08AB66 0x08AB6A 0x08AB6E 0x08AB72 0x08AB76 0x08AB78 0x08AB7C */
    r->d[0] = rd32(m, object + 0x18u);
    wr32(m, object + 8u, rd32(m, object + 8u) + r->d[0]);
    r->d[0] = rd32(m, object + (track_player ? 0x72u : 0x1Cu));
    wr32(m, object + 12u, rd32(m, object + 12u) + r->d[0]);
    if (track_player) {
        uint32_t velocity = rd32(m, object + 0x72u);
        r->d[0] = (uint32_t)((int32_t)(rd32(m, object + 0x1Cu) - velocity) >> 4);
        wr32(m, object + 0x72u, velocity + r->d[0]);
    }

    /* 0x08ABDA 0x08ABE0 0x08ABE2 0x08ABE4 0x08ABE8 0x08ABEC 0x08ABF0 0x08ABF4 0x08ABF6 */
    push_long(m, r, 0x08ABE0u);
    if (Gl_025632(m, r))
        return -1;
    damage = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], damage);
    if (damage) {
        uint16_t health;
        damage &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], damage);
        health = rd16(m, object + 0x36u) - damage;
        wr16(m, object + 0x36u, health);
        if (health & 0x8000u)
            return -1; /* 0x08ACE6 (no capture reaches it yet, not counted) */
        if (rd16(m, object + 0x3Au) & 0x8000u)
            wr16(m, object + 0x3Au, 1u);
    }
    /* 0x08ABFC 0x08AC00 0x08AC04 0x08AC06 0x08AC08 0x08AC0C 0x08AC0E */
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u));
    flash = rd16(m, object + 0x3Au);
    if (!(flash & 0x8000u)) {
        wr16(m, object + 0x3Au, --flash);
        if (!(flash & 0x8000u))
            r->d[3] = 2u;
    }
    /* 0x08AC10 0x08AC14 0x08AC18 0x08AC1C 0x08AC22 0x08AC28 0x08AC2C 0x08AC30 */
    r->d[0] = rd32(m, object + 8u);
    r->d[1] = rd32(m, object + 12u);
    r->d[5] = set_word(r->d[5], rd16(m, object + 0x62u));
    r->a[0] = 0x0C1758u;
    push_long(m, r, 0x08AC28u);
    if (Gl_02DB44(m, r))
        return -1;
    wr16(m, object + 0x24u, (uint16_t)r->d[0]);
    wr16(m, object + 0x26u, (uint16_t)r->d[1]);

    /* 0x08ACCC 0x08ACD0 0x08ACD4 0x08ACD8 0x08ACDC 0x08ACE0 0x08ACE4 0x08AD24 0x08AD26 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x80u);
    if ((uint16_t)r->d[0] > 0x100u) {
        wr16(m, object, 0);
    } else {
        r->d[1] = set_word(r->d[1], r->d[1] + 0xB0u);
        if ((uint16_t)r->d[1] > 0x160u)
            wr16(m, object, 0);
    }
    r->a[7] += 4u;
    return 0;
}
