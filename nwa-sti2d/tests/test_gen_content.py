import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))
import gen_content as g

OK = "category: Maths\ntitle: Ohm\nkeywords: loi, ohm\n\nU = R x I\n"

def expect_fail(text, label):
    try:
        g.parse(text)
    except ValueError:
        return
    raise SystemExit("FAIL: " + label)

def test_parse_ok():
    f = g.parse(OK)
    assert len(f) == 1 and f[0]["title"] == "Ohm" and f[0]["body"] == "U = R x I", f

def test_two_blocks():
    assert len(g.parse(OK + "---\n" + OK.replace("Ohm", "Joule"))) == 2

def test_rejects_non_ascii():
    expect_fail(OK.replace("Ohm", "Ohm\u00e9"), "non ascii")

def test_rejects_long_line():
    expect_fail(OK + "x" * 41 + "\n", "long line")

def test_rejects_empty_title():
    expect_fail(OK.replace("title: Ohm", "title:"), "empty title")

def test_emit_has_count():
    c, h = g.emit(g.parse(OK))
    assert "FICHES_COUNT = 1" in c and "extern const Fiche FICHES[]" in h

for n, fn in list(globals().items()):
    if n.startswith("test_"):
        fn()
print("test_gen_content OK")
