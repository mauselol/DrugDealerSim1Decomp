import struct
import unittest
from types import SimpleNamespace

from tools.explain import Row, references, report


class Explain(unittest.TestCase):
    def explain(self, game, ours):
        return "\n".join(report(game, ours, {7: 42}, {100: "Work"}, lambda addr, size: b"A" * size))

    def test_shifted_call_uses_object_offset_and_addend(self):
        obj = SimpleNamespace(secs=[(0, 0, 0, [(8, 1, 4)])], syms={1: ("Work", 0, 0, 0, 2)})
        refs = references(obj, bytes(8) + struct.pack("<i", 4), ("f", 0, 1, 0, 2), 0, {"Work": 96})
        text = self.explain([Row(2, "call", 100)], [Row(7, "call", refs[8])])
        self.assertIn("shifted calls: Work", text)
        self.assertIn("~line 42", text)

    def test_repeated_call_does_not_hide_an_extra_call(self):
        game = [Row(2, "call", 100), Row(4, "call", 200), Row(6, "call", 100)]
        text = self.explain(game, [*game[:1], Row(3, "call", 100), *game[1:]])
        self.assertIn("1 unpaired YOURS calls: Work", text)
        self.assertNotIn("agree in order", text)

    def test_wrong_constant_at_a_new_offset(self):
        text = self.explain([Row(3, "load", 100)], [Row(7, "load", b"B")])
        self.assertIn("check constant", text)

    def test_jump_must_land_on_the_paired_operation(self):
        game = [Row(0, "jump", edge=3), Row(2, "read"), Row(3, "end")]
        tail = [Row(5, "read"), Row(7, "end")]
        self.assertIn("paired destinations", self.explain(game, [Row(0, "jump", edge=7), *tail]))
        self.assertIn("check edge", self.explain(game, [Row(0, "jump", edge=5), *tail]))

    def test_register_renames_do_not_print_bogus_kinds(self):
        text = self.explain([Row(0, "mov rbx, rax")], [Row(0, "mov rdi, rax")])
        self.assertIn("Registers YOURS->GAME: rdi->rbx", text)
        self.assertNotIn("0 (", text)

    def test_moved_store(self):
        game = [Row(1, "read"), Row(2, "add"), Row(3, "store")]
        text = self.explain(game, [Row(7, "store"), Row(8, "read"), Row(9, "add")])
        self.assertIn("possible moves: store", text)
        self.assertIn("~line 42", text)

    def test_every_kind_of_real_difference_is_reported(self):
        cases = [
            ([Row(0, "add eax, 5")], [Row(0, "add eax, 6")], "other GAME"),
            ([Row(0, "mov rax, qword ptr [rcx + 0x10]")], [Row(0, "mov rax, qword ptr [rcx + 0x14]")],
             "other GAME"),
            ([Row(0, "call", 100), Row(5, "call", 200)], [Row(0, "call", 200), Row(5, "call", 100)],
             "unpaired GAME calls"),
            ([Row(0, "call", 100)], [Row(0, "call", 100), Row(5, "call", 200)], "unpaired YOURS calls"),
            ([Row(0, "jg", edge=5), Row(5, "ret")], [Row(0, "ja", edge=5), Row(5, "ret")], "other YOURS"),
            ([Row(0, "je", edge=5), Row(5, "ret")], [Row(0, "je", edge=7), Row(5, "ret"), Row(7, "ret")],
             "check edge"),
            ([Row(0, "mov rbx, qword ptr [rsp + 8]")], [Row(0, "mov rbx, qword ptr [rsp + 16]")], "stack"),
        ]
        for game, ours, expected in cases:
            with self.subTest(expected=expected):
                self.assertIn(expected, self.explain(game, ours))
