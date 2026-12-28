"""Shared pieces for the Rubik's Cube video: colours, text, the cube and the flat net."""
from pathlib import Path

import manimpango
import numpy as np
from manim import *

for font in (Path(__file__).parent / "fonts").glob("*.ttf"):
    manimpango.register_font(str(font))

# Channel colours, taken from the banner
NAVY, GRID, GOLD, SKY = "#000B3D", "#1B1D6E", "#FFDE59", "#C1DBFF"
GOOD, BAD, DIM = "#4ADE80", "#FF5C5C", "#39406F"
PLASTIC = "#05060F"

# Faces in the same order as cube.h: U D F B L R
U, D, F, B, L, R = range(6)
LETTERS = "UDFBLR"
COLORS = ["#F7F7F7", "#FFD21F", "#17B65A", "#2F6BFF", "#FF8A1F", "#E5322D"]

# x = right, y = up, z = toward you. Which way each face's columns, rows and front point.
SIDES = np.array([
    [[1, 0, 0], [0, 0, -1], [0, 1, 0]],
    [[1, 0, 0], [0, 0, 1], [0, -1, 0]],
    [[1, 0, 0], [0, 1, 0], [0, 0, 1]],
    [[-1, 0, 0], [0, 1, 0], [0, 0, -1]],
    [[0, 0, 1], [0, 1, 0], [-1, 0, 0]],
    [[0, 0, -1], [0, 1, 0], [1, 0, 0]],
], dtype=float)


# ---------- text and small shapes ----------

def text(s, size=36, color=WHITE, bold=True, mono=False):
    # drawn large, then shrunk: small Pango text has uneven letter spacing
    t = Text(s, font="IBM Plex Mono" if mono else "Poppins", font_size=96, color=color,
             weight=BOLD if bold else NORMAL, disable_ligatures=True)
    return t.scale(size / 96)


def on_line(s, size, x, y, color=WHITE):
    """Text centred at x with its baseline at y, so neighbouring labels line up."""
    drop = text("y", size).height - text("x", size).height if any(c in "gjpqy" for c in s) else 0
    return text(s, size, color).move_to([x, 0, 0]).align_to([0, y - drop, 0], DOWN)


def tick(size=0.4, color=GOOD):
    m = VMobject(color=color, stroke_width=22 * size)
    return m.set_points_as_corners([[-0.5, 0, 0], [-0.12, -0.38, 0], [0.55, 0.42, 0]]).scale(size)


def cross(size=0.4, color=BAD):
    return VGroup(Line([-1, -1, 0], [1, 1, 0]), Line([-1, 1, 0], [1, -1, 0])).set_stroke(color, 22 * size).scale(size * 0.42)


def panel(w, h, color=SKY, fill="#0A1656"):
    return RoundedRectangle(width=w, height=h, corner_radius=0.15, stroke_color=color,
                            stroke_width=2.5, fill_color=fill, fill_opacity=1)


class ChannelScene(Scene):
    """A scene on the channel's navy grid."""
    def setup(self):
        lines = VGroup()
        for x in np.arange(-16, 17) * 0.444:
            lines.add(Line([x, -4, 0], [x, 4, 0]))
        for y in np.arange(-9, 10) * 0.444:
            lines.add(Line([-7.12, y, 0], [7.12, y, 0]))
        self.grid = lines.set_stroke(GRID, 1.5, 0.55)
        self.add(self.grid)

    def get_moving_and_static_mobjects(self, animations):
        # Manim keeps still objects as a cached picture. The cube replaces its own parts every
        # frame, which leaves old ones behind in that picture, so only the grid is cached.
        return [m for m in self.mobjects if m is not self.grid], self.grid.get_family()


# ---------- the cube ----------

def rotate_about(v, axis, angle):
    v, axis = np.asarray(v, float), np.asarray(axis, float)
    along = (v @ axis)[..., None] * axis
    return along + (v - along) * np.cos(angle) + np.cross(axis, v) * np.sin(angle)


def sticker_pos(face, i):
    right, up, out = SIDES[face]
    return right * (i % 3 - 1) + up * (1 - i // 3) + out * 1.5


def turned(state, face, clockwise=True):
    """The 54 stickers after a quarter turn, worked out by rotating points in space."""
    axis, new = SIDES[face][2], list(state)
    where = {tuple(np.round(sticker_pos(f, i) * 2).astype(int)): f * 9 + i for f in range(6) for i in range(9)}
    for f in range(6):
        for i in range(9):
            p = sticker_pos(f, i)
            if p @ axis > 0.5:
                q = rotate_about(p, axis, -PI / 2 if clockwise else PI / 2)
                new[where[tuple(np.round(q * 2).astype(int))]] = state[f * 9 + i]
    return new


SOLVED = [f for f in range(6) for _ in range(9)]


class Camera3D:
    def __init__(self, yaw=0.6, pitch=0.5, zoom=1.0, distance=9.0):
        self.yaw, self.pitch, self.zoom = ValueTracker(yaw), ValueTracker(pitch), ValueTracker(zoom)
        self.target = ValueTracker(0)       # how far right the camera looks
        self.distance = distance
        self.center = np.array(ORIGIN, float)

    def toward(self):
        y, p = self.yaw.get_value(), self.pitch.get_value()
        return np.array([np.cos(p) * np.sin(y), np.sin(p), np.cos(p) * np.cos(y)])

    def depth(self, p):
        return np.asarray(p, float) @ self.toward()

    def project(self, p):
        y, t = self.yaw.get_value(), self.pitch.get_value()
        p = np.asarray(p, float) - [self.target.get_value(), 0, 0]
        x = p @ [np.cos(y), 0, -np.sin(y)]
        h = p @ [-np.sin(t) * np.sin(y), np.cos(t), -np.sin(t) * np.cos(y)]
        k = self.zoom.get_value() * self.distance / (self.distance - p @ self.toward())
        return np.stack([x * k, h * k, np.zeros_like(x)], axis=-1) + self.center


def quad(cam, corners, color, stroke=None):
    m = Polygon(*cam.project(np.array(corners)), stroke_width=0, fill_color=color, fill_opacity=1)
    if stroke:
        m.set_stroke(stroke, 1.5)
    return m


def square_at(center, right, up, size):
    return [center + (right * a + up * b) * size / 2 for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1))]


class CubeView(VGroup):
    """A 3D cube, redrawn every frame so the camera and one layer can move."""
    def __init__(self, cam, state=None, **kw):
        super().__init__(**kw)
        self.cam, self.state = cam, list(state or SOLVED)
        self.layer, self.angle = F, ValueTracker(0)
        self.palette = COLORS + [DIM]
        self.add_updater(lambda m: m.redraw())
        self.redraw()

    def redraw(self):
        axis = SIDES[self.layer][2]
        cam_pos = self.cam.toward() * self.cam.distance
        near_first = cam_pos @ axis > 0.5
        parts = VGroup()
        for moving in ((False, True) if near_first else (True, False)):
            angle = self.angle.get_value() if moving else 0
            parts.add(*self.slab(axis, moving, angle, cam_pos))
        self.submobjects = list(parts)

    def slab(self, axis, moving, angle, cam_pos):
        """One side of the cut is a box, so hiding faces that point away is enough."""
        low, high = (0.5, 1.5) if moving else (-1.5, 0.5)
        rot = lambda v: rotate_about(v, axis, angle)
        out = []
        for right, up, normal in SIDES:
            along = normal @ axis
            offset = normal * 1.5 if abs(along) < 0.5 else normal * (high if along > 0 else -low)
            w = [np.array([1.5 * a, 1.5 * b]) for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
            pts = np.array([offset + right * a + up * b for a, b in w])
            if abs(along) < 0.5:        # a side of the box: clip it at the cut
                h = pts @ axis
                pts = pts + np.outer(np.clip(h, low, high) - h, axis)
            pts = rot(pts)
            if (cam_pos - pts.mean(axis=0)) @ rot(normal) > 0:
                out.append(quad(self.cam, pts, PLASTIC, PLASTIC))
        for f in range(6):
            right, up, normal = SIDES[f]
            for i in range(9):
                p = sticker_pos(f, i)
                if (p @ axis > 0.6) != moving:
                    continue
                c, n = rot(p), rot(normal)
                if (cam_pos - c) @ n > 0:
                    out.append(quad(self.cam, square_at(c + n * 0.01, rot(right), rot(up), 0.88),
                                    self.palette[self.state[f * 9 + i]]))
        return out

    def play_turn(self, scene, face, clockwise=True, run_time=1.0, extra=()):
        self.layer = face
        self.angle.set_value(0)
        scene.play(self.angle.animate.set_value(-PI / 2 if clockwise else PI / 2), *extra, run_time=run_time)
        self.state = turned(self.state, face, clockwise)
        self.angle.set_value(0)
        self.redraw()


# ---------- the cube unfolded flat ----------

NET_SPOT = {U: (0, 1), L: (-1, 0), F: (0, 0), R: (1, 0), B: (2, 0), D: (0, -1)}


class Net(VGroup):
    """The cube unfolded: net.cell[f][i] is one sticker, net.num[f][i] its number."""
    def __init__(self, cell=0.55, state=None, numbers=None, gap=0.12, **kw):
        super().__init__(**kw)
        state = state or SOLVED
        self.size, self.cell, self.num = cell, [], []
        step = 3 * cell + gap
        for f in range(6):
            cx, cy = NET_SPOT[f]
            row, nums = [], []
            for i in range(9):
                s = Square(cell * 0.9, stroke_width=0, fill_color=COLORS[state[f * 9 + i]], fill_opacity=1)
                s.move_to([(cx - 0.5) * step + (i % 3 - 1) * cell, cy * step + (1 - i // 3) * cell, 0])
                row.append(s)
                if numbers is not None:
                    n = text(str(numbers[f * 9 + i]), cell * 40, WHITE if state[f * 9 + i] in (B, R) else NAVY, mono=True)
                    nums.append(n.move_to(s))
            self.cell.append(row)
            self.num.append(nums)
            self.add(*row)
        for nums in self.num:
            self.add(*nums)

    def face(self, f):
        return VGroup(*self.cell[f])

    def pick(self, f, *idx):
        return VGroup(*[self.cell[f][i] for i in idx])
