# scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
# Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
"""Tests of the vector picture converter: geometry against known shapes, the pack's layout, refusals.

    python -m unittest discover -s tools/ui-vec
"""

import math
import struct
import unittest

import vecpack as vp


def quad_point(q, t):
    (x0, y0), (x1, y1), (x2, y2) = q
    u = 1 - t
    return (u * u * x0 + 2 * u * t * x1 + t * t * x2, u * u * y0 + 2 * u * t * y1 + t * t * y2)


def svg(body, vb='0 0 24 24'):
    return '<svg xmlns="http://www.w3.org/2000/svg" viewBox="%s">%s</svg>' % (vb, body)


class Geometry(unittest.TestCase):
    def test_a_circle_stays_on_its_radius(self):
        vb, layers, paints = vp.compile_svg(svg('<circle cx="12" cy="12" r="10" fill="#fff"/>'), 'c')
        self.assertEqual(len(layers), 1)
        kind, paint, half, quads, bounds = layers[0]
        self.assertEqual(kind, vp.FILL_NONZERO)
        worst = 0.0
        for q in quads:
            for i in range(11):
                x, y = quad_point(q, i / 10)
                worst = max(worst, abs(math.hypot(x - 12, y - 12) - 10))
        self.assertLess(worst, 0.05)
        self.assertAlmostEqual(bounds[0], 2, delta=0.2)
        self.assertAlmostEqual(bounds[3], 22, delta=0.2)

    def test_relative_commands_and_lines_close_a_square(self):
        vb, layers, _ = vp.compile_svg(svg('<path d="m4 4h16v16h-16z" fill="red"/>'), 's')
        quads = layers[0][3]
        self.assertEqual(len(quads), 4)
        for q in quads:
            for p in q:
                self.assertTrue(abs(p[0] - 4) < 1e-9 or abs(p[0] - 20) < 1e-9 or abs(p[1] - 4) < 1e-9 or
                                abs(p[1] - 20) < 1e-9, p)

    def test_a_group_transform_moves_and_scales(self):
        _, layers, _ = vp.compile_svg(svg('<g transform="translate(10 2) scale(2)"><path d="M0 0L1 0" '
                                          'stroke="#fff" stroke-width="1" fill="none"/></g>'), 't')
        kind, _, half, quads, _ = layers[0]
        self.assertEqual(kind, vp.STROKE)
        self.assertAlmostEqual(half, 1.0)  # width 1 scaled by 2, halved
        self.assertEqual(quads[0][0], (10.0, 2.0))
        self.assertEqual(quads[0][2], (12.0, 2.0))

    def test_a_cubic_splits_until_its_quadratics_fit(self):
        _, layers, _ = vp.compile_svg(svg('<path d="M2 12C2 2 22 2 22 12" stroke="#fff" fill="none"/>'), 'cu')
        quads = layers[0][3]
        self.assertGreater(len(quads), 1)

        def cubic(t):
            u = 1 - t
            return (u ** 3 * 2 + 3 * u * u * t * 2 + 3 * u * t * t * 22 + t ** 3 * 22,
                    u ** 3 * 12 + 3 * u * u * t * 2 + 3 * u * t * t * 2 + t ** 3 * 12)

        samples = [cubic(i / 400) for i in range(401)]
        for q in quads:
            for i in range(9):
                p = quad_point(q, i / 8)
                d = min(math.hypot(p[0] - s[0], p[1] - s[1]) for s in samples)
                self.assertLess(d, vp.TOLERANCE + 0.05)

    def test_an_arc_ends_where_it_was_asked_to(self):
        _, layers, _ = vp.compile_svg(svg('<path d="M4 12a8 8 0 0 1 16 0" stroke="#fff" fill="none"/>'), 'a')
        quads = layers[0][3]
        self.assertAlmostEqual(quads[0][0][0], 4)
        self.assertAlmostEqual(quads[-1][2][0], 20)
        self.assertAlmostEqual(quads[-1][2][1], 12)
        for q in quads:  # the upper half of the circle of radius 8 round (12, 12)
            for i in range(5):
                x, y = quad_point(q, i / 4)
                self.assertAlmostEqual(math.hypot(x - 12, y - 12), 8, delta=0.05)
                self.assertLessEqual(y, 12 + 1e-6)


    def test_arc_flags_may_run_into_the_next_number(self):
        a = vp.compile_svg(svg('<path d="M20 19A2 2 0 0022 17" stroke="#fff" fill="none"/>'), 'f')[1][0][3]
        b = vp.compile_svg(svg('<path d="M20 19A2 2 0 0 0 22 17" stroke="#fff" fill="none"/>'), 'f')[1][0][3]
        self.assertEqual(a, b)
        self.assertAlmostEqual(a[-1][2][0], 22)


class Paints(unittest.TestCase):
    def test_current_color_and_opacity(self):
        _, layers, paints = vp.compile_svg(svg('<path d="M0 0H4V4Z" fill="currentColor" opacity="0.5"/>'), 'p')
        kind, c0, _, op, _ = paints[layers[0][1]]
        self.assertEqual(kind, vp.PAINT_CURRENT)
        self.assertAlmostEqual(op, 0.5)

    def test_a_linear_gradient_takes_the_shape_bounds(self):
        body = ('<defs><linearGradient id="g" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ff0000"/>'
                '<stop offset="1" stop-color="#0000ff" stop-opacity="0.5"/></linearGradient></defs>'
                '<rect x="2" y="4" width="10" height="8" fill="url(#g)"/>')
        _, layers, paints = vp.compile_svg(svg(body), 'g')
        kind, c0, c1, _, v = paints[layers[0][1]]
        self.assertEqual(kind, vp.PAINT_LINEAR)
        self.assertEqual(c0, 0xffff0000)
        self.assertEqual(c1 >> 24, 128)
        self.assertEqual(v, [2, 4, 2, 12])


class Refusals(unittest.TestCase):
    def test_unknown_elements_and_transforms_stop_the_build(self):
        with self.assertRaises(vp.VecError):
            vp.compile_svg(svg('<text x="0" y="0">a</text>'), 'x')
        with self.assertRaises(vp.VecError):
            vp.compile_svg(svg('<g transform="skewX(10)"><path d="M0 0L1 1" stroke="#fff"/></g>'), 'x')
        with self.assertRaises(vp.VecError):
            vp.compile_svg(svg('<path d="M0 0L1 1" fill="hotpink"/>'), 'x')


class Pack(unittest.TestCase):
    def test_header_tables_and_quantised_points(self):
        pic = vp.compile_svg(svg('<path d="M0 0H24V24H0Z" fill="#fff"/>'), 'sq')
        data = vp.pack([('sq', pic)])
        magic, version, pics, layers, paints, segs, names, _ = struct.unpack_from('<8I', data, 0)
        self.assertEqual((magic, version, pics, layers, paints, segs), (vp.MAGIC, 1, 1, 1, 1, 4))
        self.assertEqual(len(data), 32 + 32 + 48 + 32 + 12 * 4 + names)
        name_off, h, x, y, w, hh, first, count = struct.unpack_from('<II4fII', data, 32)
        self.assertEqual(h, vp.name_hash('sq'))
        self.assertEqual((x, y, w, hh, first, count), (0, 0, 24, 24, 0, 1))
        seg = struct.unpack_from('<6H', data, 32 + 32 + 48 + 32)
        # value 0 sits half a viewBox left of the box: (0 - (-12)) / 48 * 65535
        self.assertEqual(seg[0], round(12 / 48 * 65535))

    def test_a_point_far_outside_the_box_is_refused(self):
        pic = vp.compile_svg(svg('<path d="M0 0L100 0" stroke="#fff"/>'), 'far')
        with self.assertRaises(vp.VecError):
            vp.pack([('far', pic)])



class LuaIcons(unittest.TestCase):
    TABLE = """-- notice
Icons = {
    -- Lucide `minus`.
    minus = '<path d="M5 12h14" />',
    dot = '<circle cx="12" cy="12" r="1" />',
}
"""

    def test_each_icon_is_a_stroked_picture_on_the_24_grid(self):
        icons = vp.lua_icons(self.TABLE, 'icons.lua')
        self.assertEqual([n for n, _ in icons], ['icon_minus', 'icon_dot'])
        box, layers, paints = vp.compile_svg(icons[0][1], 'minus')
        self.assertEqual(list(box), [0.0, 0.0, 24.0, 24.0])
        self.assertEqual(len(layers), 1)
        kind, _, half, quads, _ = layers[0]
        self.assertEqual(kind, vp.STROKE)
        self.assertAlmostEqual(half, vp.ICON_STROKE / 2.0)

    def test_a_line_it_cannot_read_is_refused_with_its_place(self):
        with self.assertRaises(vp.VecError) as e:
            vp.lua_icons('Icons = {\n    broken = "<path/>",\n}\n', 'icons.lua')
        self.assertIn('icons.lua:2', str(e.exception))

if __name__ == '__main__':
    unittest.main()
