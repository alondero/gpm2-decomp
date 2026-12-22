"""Shared pytest configuration for the boot integration tests.

The boot executable is instructed to keep its window hidden so that test
runs never activate windows or steal focus from the user. Posted messages
reach hidden windows identically, so the integration coverage is unchanged.
"""
import os

os.environ["GPM2_HEADLESS"] = "1"


def pytest_collection_modifyitems(config, items):
    """GPM2_TEST_SHARD=k/n keeps every n-th test, starting at k; tools/verify.py runs all n at once."""
    shard = os.environ.get("GPM2_TEST_SHARD")
    if shard:
        index, count = map(int, shard.split("/"))
        config.hook.pytest_deselected(items=[item for place, item in enumerate(items) if place % count != index])
        items[:] = items[index::count]
