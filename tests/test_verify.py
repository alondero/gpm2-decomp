"""The verification gate runs the tests in parts; the parts must add up to the whole suite."""
import concurrent.futures
import os
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

from tools import verify  # noqa: E402


def collected(arguments, shard=None):
    env = {key: value for key, value in os.environ.items() if key != "GPM2_TEST_SHARD"}
    if shard:
        env["GPM2_TEST_SHARD"] = shard
    result = subprocess.run([sys.executable, "-m", "pytest", *arguments, "--collect-only", "-q", "--color=no"],
                            cwd=ROOT, capture_output=True, text=True, env=env)
    return [line.strip() for line in result.stdout.splitlines() if "::" in line]


def test_parts_run_every_test_exactly_once():
    with concurrent.futures.ThreadPoolExecutor() as pool:
        everything = pool.submit(collected, ["tests"])
        parts = [name for names in pool.map(lambda part: collected(*part), verify.test_parts()) for name in names]
        whole = everything.result()
    assert whole
    assert sorted(parts) == sorted(whole)


def test_boot_parts_have_their_own_scratch_folders():
    shards = [shard for _, shard in verify.test_parts() if shard]
    assert len(shards) > 1 and len(set(shards)) == len(shards)
    folders = set()
    for shard in shards:
        code = "import sys; sys.path.insert(0, 'tests'); import test_boot_input_timer as t; print(t.TRACE); print(t.CONTROL_TRACE)"
        result = subprocess.run([sys.executable, "-c", code], cwd=ROOT, capture_output=True, text=True,
                                env=dict(os.environ, GPM2_TEST_SHARD=shard), check=True)
        folders.update(result.stdout.split("\n")[:2])
    assert len(folders) == 2 * len(shards)


def test_one_failing_part_fails_the_gate(tmp_path, capsys):
    good, bad = tmp_path / "test_good.py", tmp_path / "test_bad.py"
    good.write_text("def test_ok():\n    pass\n")
    bad.write_text("def test_broken():\n    assert 1 == 2\n")
    # Without a root of its own, pytest also walks the temp folder, whose files come and go.
    root = "--rootdir=%s" % tmp_path
    verify.run_parts([([root, str(good)], None)])
    with pytest.raises(SystemExit) as failure:
        verify.run_parts([([root, str(good)], None), ([root, str(bad)], None)])
    assert failure.value.code
    assert "test_broken" in capsys.readouterr().out
