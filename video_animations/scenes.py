"""Animations for "I Taught My Computer to Solve a Rubik's Cube", in script order.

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
