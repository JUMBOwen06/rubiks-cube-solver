"""Animations for "I Taught My Computer to Solve a Rubik's Cube"

# quick preview of one scene
python -m manim -pql scenes.py S01_BigNumber

# one scene at 1080p, 60 FPS
python -m manim -qh scenes.py S01_BigNumber

# every scene at 1080p, 60 FPS
python -m manim -qh -a scenes.py

To give a line more or less time, change the self.wait(...) next to it.
"""
from common import *


class S01_BigNumber(ChannelScene):
    """Section 2: "Because of this number." """
    def construct(self):
        number = text("43,252,003,274,489,856,000", 58, GOLD, mono=True)
        self.play(AddTextLetterByLetter(number, time_per_char=0.09))
        label = text("ways to arrange a Rubik's Cube", 36, SKY).next_to(number, DOWN, buff=0.45)
        self.play(FadeIn(label, shift=UP * 0.2))
        self.wait(3)

        # "Say your computer could check a billion of them every second."
        self.play(VGroup(number, label).animate.scale(0.62).to_edge(UP, buff=0.7))
        rate = text("1,000,000,000 checked every second", 36).next_to(label, DOWN, buff=0.9)
        self.play(FadeIn(rate, shift=UP * 0.2))
        self.wait(1.5)

        # "Going through them all would take more than thirteen hundred years."
        bar = RoundedRectangle(width=11, height=0.7, corner_radius=0.2, stroke_color=SKY, stroke_width=3).shift(DOWN * 1.2)
        years = text("1,300+ years", 58, GOLD).next_to(bar, DOWN, buff=0.45)
        sliver = Rectangle(width=0.05, height=0.44, stroke_width=0, fill_color=GOLD, fill_opacity=1)
        sliver.move_to(bar.get_left() + RIGHT * 0.2)
        self.play(Create(bar), FadeIn(sliver))
        self.play(FadeIn(years, scale=0.8))
        self.wait(6)



class S02_CubeToNumbers(ChannelScene):
    """Section 3: "You see a cube with colours on it. My program sees a list of 54 numbers." """
    def folded(self, t):
        """The six faces as 3D squares: t = 0 is a cube, t = 1 is flat."""
        a, x, y = PI / 2 * t, np.array([1.0, 0, 0]), np.array([0, 1.0, 0])
        faces = {}
        for f, hinge, axis, turn in (
            (F, [0, 0, 1.5], x, 0), (U, [0, 1.5, 1.5], x, a), (D, [0, -1.5, 1.5], x, -a),
            (R, [1.5, 0, 1.5], y, -a), (L, [-1.5, 0, 1.5], y, a),
        ):
            hinge = np.array(hinge)
            right, up, out = SIDES[f]
            faces[f] = (hinge + rotate_about(out * 1.5 - hinge, axis, turn),
                        rotate_about(right, axis, turn), rotate_about(up, axis, turn))
        # the back face hangs off the far edge of the right face, so it turns twice as far
        center, right, _ = faces[R]
        right_b, up_b = rotate_about(SIDES[B][0], y, -2 * a), SIDES[B][1]
        faces[B] = (center + right * 1.5 + right_b * 1.5, right_b, up_b)
        return faces

    def draw(self):
        g = VGroup()
        faces = self.folded(self.t.get_value())
        for f in sorted(faces, key=lambda k: self.cam.depth(faces[k][0])):
            c, right, up = faces[f]
            g.add(quad(self.cam, square_at(c, right, up, 3), PLASTIC, PLASTIC))
            for i in range(9):
                g.add(quad(self.cam, square_at(c + right * (i % 3 - 1) + up * (1 - i // 3), right, up, 0.88), COLORS[f]))
        return g

    def construct(self):
        self.cam, self.t = Camera3D(zoom=1.15), ValueTracker(0)
        cube = always_redraw(self.draw)
        self.play(FadeIn(cube))
        self.play(self.cam.yaw.animate.set_value(-0.5), run_time=3)

        # "Six faces, nine stickers each, so 54 stickers."
        cam = self.cam
        self.play(self.t.animate.set_value(1), cam.yaw.animate.set_value(0), cam.pitch.animate.set_value(0),
                  cam.target.animate.set_value(1.5), cam.zoom.animate.set_value(0.57),
                  run_time=3)
        cube.clear_updaters()
        self.play(cube.animate.shift(UP * 0.55))
        self.wait(2)

        # "Every sticker gets a number from zero to five that stands for its colour."
        faces, nums = self.folded(1), {}
        for f in range(6):
            c, right, up = faces[f]
            nums[f] = VGroup(*[
                text(str(f), 26, NAVY if f in (U, D, L, F) else WHITE, mono=True)
                .move_to(cam.project(c + right * (i % 3 - 1) + up * (1 - i // 3)) + UP * 0.55) for i in range(9)])
        key = VGroup(*[
            VGroup(Square(0.5, stroke_width=0, fill_color=COLORS[f], fill_opacity=1), text(f"= {f}", 32, mono=True))
            .arrange(RIGHT, buff=0.2) for f in range(6)]).arrange(RIGHT, buff=0.75).to_edge(DOWN, buff=0.55)
        for f in range(6):
            self.play(FadeIn(key[f], shift=UP * 0.2), LaggedStartMap(FadeIn, nums[f], lag_ratio=0.05), run_time=0.8)
        self.wait(5)



class S03_IsItSolved(ChannelScene):
    """Section 3: "If all nine stickers match the one in the middle, on all six faces, you're done." """
    def construct(self):
        net = Net(0.62, numbers=SOLVED).shift(UP * 0.35)
        self.play(FadeIn(net))
        self.wait(1.5)
        ticks = VGroup()
        for f in (U, L, F, R, B, D):
            middle = SurroundingRectangle(net.cell[f][4], color=GOLD, buff=0.03, stroke_width=6)
            whole = SurroundingRectangle(net.face(f), color=GOOD, buff=0.04, stroke_width=6)
            self.play(Create(middle), run_time=0.35)
            self.play(ReplacementTransform(middle, whole), run_time=0.45)
            ticks.add(whole)
        done = VGroup(tick(0.5), text("solved", 44, GOOD)).arrange(RIGHT, buff=0.3)
        self.play(FadeIn(done.next_to(net, DOWN, buff=0.35), shift=UP * 0.2))
        self.wait(4)



class S04_FrontTurn(ChannelScene):
    """Section 3: "Watch what happens when I turn one face." """
    def construct(self):
        cam = Camera3D(yaw=0.55, pitch=0.45, zoom=0.92)
        cam.center = LEFT * 4.1 + UP * 0.3
        cube, net = CubeView(cam), Net(0.52).shift(RIGHT * 3.0 + UP * 0.3)
        self.play(FadeIn(cube), FadeIn(net))
        self.wait(1)

        # "The nine stickers on the front spin around. But the stickers along the edge move too."
        face = net.face(F)
        edge = [net.pick(U, 6, 7, 8), net.pick(R, 0, 3, 6), net.pick(D, 2, 1, 0), net.pick(L, 8, 5, 2)]
        rest = VGroup(*[s for row in net.cell for s in row if s not in [*face, *[c for e in edge for c in e]]])
        self.play(rest.animate.set_opacity(0.18), run_time=0.8)
        moving = VGroup(face, *edge)
        cube.play_turn(self, F, run_time=3.5,
                       extra=[Rotate(moving, -PI / 2, about_point=net.cell[F][4].get_center())])
        self.wait(1)

        # "Three from the top go to the right. Three from the right go to the bottom..."
        for group in edge:
            box = SurroundingRectangle(group, color=GOLD, buff=0.04, stroke_width=6)
            self.play(Create(box), run_time=0.4)
            self.wait(1.3)
            self.play(FadeOut(box), run_time=0.3)

        # "So a single turn moves 20 stickers. Eight on the face, and 12 around the outside."
        total = VGroup(text("8", 60, GOLD), text("on the face", 30, SKY), text("+", 48), text("12", 60, GOLD),
                       text("around it", 30, SKY), text("=", 48), text("20", 72, GOLD)).arrange(RIGHT, buff=0.3)
        total.to_edge(DOWN, buff=0.45)
        inner = VGroup(*[SurroundingRectangle(s, color=WHITE, buff=0.0, stroke_width=5) for i, s in enumerate(face) if i != 4])
        outer = VGroup(*[SurroundingRectangle(s, color=GOLD, buff=0.0, stroke_width=5) for e in edge for s in e])
        self.play(Create(inner), FadeIn(total[:2]), run_time=1)
        self.wait(1.5)
        self.play(Create(outer), FadeIn(total[2:5]), run_time=1)
        self.wait(1.5)
        self.play(FadeIn(total[5:], scale=0.7))
        self.wait(5)



class S05_WhyAreYouBlue(ChannelScene):
    """Section 4: "My code picked up three stickers from the back face itself." """
    TOP, LEFT_COL, BOTTOM, RIGHT_COL = (U, (2, 1, 0)), (L, (0, 3, 6)), (D, (6, 7, 8)), (R, (8, 5, 2))

    def carry(self, net, source, slot, target, pause=0.4):
        """Copy three stickers into the holding box, then put them down on the target."""
        held = source.copy()
        self.play(held.animate.arrange(RIGHT, buff=0.08).move_to(slot), run_time=1)
        self.wait(pause)
        self.play(*[Transform(held[k], target[k].copy().set_fill(held[k].get_fill_color())) for k in range(3)], run_time=1)
        for k in range(3):
            target[k].set_fill(held[k].get_fill_color())
        self.remove(held)

    def construct(self):
        net = Net(0.6).shift(UP * 0.45)
        slot = panel(2.4, 0.95).move_to(DOWN * 3.0 + RIGHT * 2.2)
        hold = text("hold on to these", 26, SKY).next_to(slot, RIGHT, buff=0.25)
        title = text("Turning the back face", 34, SKY).move_to(DOWN * 3.0 + LEFT * 3.7)
        self.play(FadeIn(net), FadeIn(title))
        self.wait(1)

        # "You have to pick up three stickers from the top ... and put them down on the left side."
        top, left = net.pick(*[self.TOP[0], *self.TOP[1]]), net.pick(L, 0, 3, 6)
        box = SurroundingRectangle(top, color=GOOD, buff=0.04, stroke_width=6)
        self.play(FadeIn(slot), FadeIn(hold), Create(box))
        self.carry(net, top, slot, left)
        self.wait(1.5)
        self.play(FadeOut(box), left.animate.set_fill(COLORS[L]), run_time=0.7)

        # "My code picked up three stickers from the back face itself."
        wrong = net.pick(B, 0, 1, 2)
        box = SurroundingRectangle(wrong, color=BAD, buff=0.04, stroke_width=6)
        self.play(Create(box))
        self.wait(0.8)
        self.carry(net, wrong, slot, left)
        self.play(Indicate(left, color=COLORS[B], scale_factor=1.15))
        self.wait(1)

        # "So every time I turned the back, it painted blue onto the left side." Four turns of the real bug.
        rings = [net.pick(f, *idx) for f, idx in (self.TOP, self.RIGHT_COL, self.BOTTOM, self.LEFT_COL)]
        self.play(FadeOut(slot), FadeOut(hold))
        count = text("turn 1", 40, GOLD).move_to(DOWN * 3.0 + RIGHT * 3)
        self.play(FadeIn(count))
        for turn in range(2, 5):
            shades = [r[0].get_fill_color() for r in rings]
            new = shades[1:] + [ManimColor(COLORS[B])]
            next_count = text(f"turn {turn}", 40, GOLD).move_to(count)
            self.play(*[r.animate.set_fill(c) for r, c in zip(rings, new)], FadeOut(count), FadeIn(next_count), run_time=0.9)
            count = next_count
            self.wait(0.4)
        self.wait(4)



class S06_WrongDirections(ChannelScene):
    """Section 5: "Imagine I give you directions to my house, and I mix up left and right." """
    def construct(self):
        grid = VGroup()
        self.at = lambda x, y: np.array([x * 1.25 - 2.6, y * 1.25 - 2.7, 0])
        for x in range(-3, 4):
            grid.add(Line(self.at(x, 0), self.at(x, 4)))
        for y in range(5):
            grid.add(Line(self.at(-3, y), self.at(3, y)))
        grid.set_stroke("#33408F", 16)
        start = VGroup(Circle(0.3, color=SKY, fill_opacity=1, fill_color=NAVY, stroke_width=6), text("you", 26, SKY))
        start[0].move_to(self.at(0, 0))
        start[1].next_to(start[0], DOWN, buff=0.12)
        roof = Polygon([-0.48, 0, 0], [0.48, 0, 0], [0, 0.45, 0])
        house = VGroup(roof, Rectangle(width=0.7, height=0.5).next_to(roof, DOWN, buff=0)).set_style(fill_color=GOLD, fill_opacity=1, stroke_width=0)
        house.move_to(self.at(2, 3))
        name = text("my house", 26, GOLD).next_to(house, UP, buff=0.12)
        steps = VGroup(*[text(s, 34) for s in ("2 blocks up", "2 blocks left", "1 block up")]).arrange(DOWN, buff=0.35, aligned_edge=LEFT)
        steps.move_to(RIGHT * 4.4 + UP * 1.6)
        self.play(FadeIn(grid), FadeIn(start), FadeIn(house), FadeIn(name))
        self.play(LaggedStartMap(FadeIn, steps, lag_ratio=0.3))
        self.wait(1)
        swap = SurroundingRectangle(steps[1], color=BAD, buff=0.14, stroke_width=5)
        note = text("should be right", 24, BAD).next_to(swap, RIGHT, buff=0.1).next_to(swap, DOWN, buff=0.1)
        steps_low = steps[2]
        self.play(Create(swap), steps_low.animate.shift(DOWN * 0.45), FadeIn(note))
        self.wait(1)

        # "You follow them, and you end up somewhere."
        path = [self.at(0, 0), self.at(0, 2), self.at(-2, 2), self.at(-2, 3)]
        dot = Dot(path[0], 0.2, color=WHITE).set_z_index(5)
        trail = TracedPath(dot.get_center, stroke_color=WHITE, stroke_width=8)
        self.add(trail, dot)
        for p in path[1:]:
            self.play(dot.animate.move_to(p), run_time=1.2, rate_func=smooth)
        lost = text("?", 60, BAD).next_to(dot, UP, buff=0.15)
        self.play(FadeIn(lost, scale=0.5))
        self.wait(1.5)

        # "Then you follow the same directions backwards, and you get home safely."
        trail.clear_updaters()
        self.play(FadeOut(lost))
        for p in path[-2::-1]:
            self.play(dot.animate.move_to(p), run_time=0.9)

        # "You're back where you started, so were my directions good? No."
        home = VGroup(tick(0.35), text("got back home", 32, GOOD)).arrange(RIGHT, buff=0.25)
        never = VGroup(cross(0.6), text("found my house", 32, BAD)).arrange(RIGHT, buff=0.25)
        VGroup(home, never).arrange(DOWN, buff=0.4, aligned_edge=LEFT).move_to(RIGHT * 4.3 + DOWN * 1.6)
        self.play(FadeIn(home, shift=LEFT * 0.2))
        self.wait(2.5)
        self.play(FadeIn(never, shift=LEFT * 0.2), Indicate(house, color=GOLD))
        self.wait(6)



class S07_BothBackwards(ChannelScene):
    """Section 5: "The face was spinning one way while the edges went the other way." """
    def arrow(self, radius, clockwise, color):
        a = Arc(radius, start_angle=PI * 0.85, angle=-PI * 0.7, stroke_width=11, color=color)
        a.add_tip(tip_length=0.34, tip_width=0.34)
        if not clockwise:
            a.flip(UP, about_point=ORIGIN)
        return a

    def turn(self, face_cw, edge_cw, run_time=2.0):
        spin = lambda cw: -PI / 2 if cw else PI / 2
        self.play(Rotate(self.face, spin(face_cw), about_point=self.hub),
                  Rotate(self.edge, spin(edge_cw), about_point=self.hub), run_time=run_time)

    def say(self, mark, words, color):
        new = VGroup(mark, text(words, 32, color)).arrange(RIGHT, buff=0.3)
        new.move_to(RIGHT * 3.4 + UP * 0.3)
        self.play(*([FadeOut(self.msg)] if self.msg else []), FadeIn(new, shift=UP * 0.15), run_time=0.7)
        self.msg = new

    def construct(self):
        self.msg, self.hub = None, LEFT * 3.2 + DOWN * 0.3
        c = 0.72
        tile = lambda x, y, col: Square(c * 0.9, stroke_width=0, fill_color=col, fill_opacity=1).move_to([x * c, y * c, 0])
        self.face = VGroup(*[tile(x, y, COLORS[D]) for x in (-1, 0, 1) for y in (-1, 0, 1)])
        ring = [(k, 2.15, F) for k in (-1, 0, 1)] + [(2.15, k, R) for k in (-1, 0, 1)]
        ring += [(k, -2.15, B) for k in (-1, 0, 1)] + [(-2.15, k, L) for k in (-1, 0, 1)]
        self.edge = VGroup(*[tile(x, y, COLORS[f]) for x, y, f in ring])
        VGroup(self.face, self.edge).shift(self.hub)
        title = text("The bottom face, seen from below", 36, SKY).to_edge(UP, buff=0.5)
        self.play(FadeIn(title), FadeIn(self.face), FadeIn(self.edge))

        # "In October I noticed the face was spinning one way while the edges went the other way."
        inner = self.arrow(0.85, False, NAVY).shift(self.hub)
        outer = self.arrow(2.25, True, WHITE).shift(self.hub)
        self.play(Create(inner), Create(outer))
        self.turn(False, True)
        self.say(cross(0.6), "face and edges disagree", BAD)
        self.wait(2)

        # "They had to match, so I flipped one of them."
        flipped = self.arrow(2.25, False, WHITE).shift(self.hub)
        self.play(ReplacementTransform(outer, flipped), run_time=1.2)
        self.turn(False, False)
        self.say(tick(0.35), "now they match", GOOD)
        self.wait(2)

        # "I flipped the wrong one. Now they matched perfectly, and they were both backwards."
        want = VGroup(text("clockwise should go", 28, SKY), self.arrow(0.5, True, GOLD)).arrange(RIGHT, buff=0.35)
        have = VGroup(text("mine went", 28, SKY), self.arrow(0.5, False, BAD)).arrange(RIGHT, buff=0.35)
        VGroup(want, have).arrange(DOWN, buff=0.45, aligned_edge=RIGHT).move_to(RIGHT * 3.6 + DOWN * 1.7)
        self.play(FadeIn(want))
        self.play(FadeIn(have))
        self.say(cross(0.6), "both backwards", BAD)
        self.wait(3)

        # "And the test still passed."
        self.turn(False, False, 1.2)
        self.turn(True, True, 1.2)
        self.say(tick(0.35), "undo test: passed", GOOD)
        self.wait(5)



class S08_HiddenSwap(ChannelScene):
    """Section 6: "If two white stickers swap places, you can't tell, because white looks like white." """
    def construct(self):
        def nine(numbers):
            g = VGroup()
            for i in range(9):
                s = Square(1.0, stroke_width=0, fill_color=COLORS[U], fill_opacity=1)
                s.move_to([(i % 3 - 1) * 1.1, (1 - i // 3) * 1.1, 0])
                g.add(VGroup(s, text(str(i), 44, NAVY, mono=True).move_to(s)) if numbers else VGroup(s))
            return g
        plain, named = nine(False).shift(LEFT * 3.4 + UP * 0.2), nine(True).shift(RIGHT * 3.4 + UP * 0.2)
        heads = VGroup(text("colours", 38, SKY).next_to(plain, UP, buff=0.45), text("numbers", 38, SKY).next_to(named, UP, buff=0.45))

        self.play(FadeIn(plain), FadeIn(heads[0]))
        self.wait(1)
        swap = lambda g: [g[0].animate(path_arc=PI / 2).move_to(g[8]), g[8].animate(path_arc=PI / 2).move_to(g[0])]
        self.play(*swap(plain), run_time=1.6)
        same = text("looks the same", 32, SKY).next_to(plain, DOWN, buff=0.45)
        self.play(FadeIn(same))
        self.wait(2)

        # "So it gives all 54 stickers their own number. Now nothing can hide."
        self.play(FadeIn(named), FadeIn(heads[1]))
        self.wait(1)
        self.play(*swap(named), run_time=1.6)
        boxes = VGroup(*[SurroundingRectangle(named[i], color=BAD, buff=0.03, stroke_width=8) for i in (0, 8)])
        caught = text("caught", 32, BAD).next_to(named, DOWN, buff=0.45)
        self.play(Create(boxes), FadeIn(caught))
        self.wait(5)