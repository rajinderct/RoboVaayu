import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "software", "control"))
import pytest
from drive import build_command


def test_forward():
    assert build_command("F", 150) == "F 150\n"

def test_lowercase_is_accepted():
    assert build_command("b", 100) == "B 100\n"

def test_stop_has_no_speed():
    assert build_command("S") == "S\n"

def test_bad_direction_rejected():
    with pytest.raises(ValueError):
        build_command("X", 100)

def test_speed_out_of_range_rejected():
    with pytest.raises(ValueError):
        build_command("F", 300)