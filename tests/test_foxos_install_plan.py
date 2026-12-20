import importlib.util
import pathlib
import unittest

SCRIPT = pathlib.Path(__file__).parents[1] / "scripts" / "foxos-install-plan.py"
SPEC = importlib.util.spec_from_file_location("foxos_install_plan", SCRIPT)
MODULE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MODULE)


class InstallPlanTests(unittest.TestCase):
    def test_custom_allocation(self):
        plan = MODULE.build_plan(200, 69)
        self.assertEqual(plan["allocation_gib"], 69)
        self.assertEqual(plan["remaining_gib"], 131)

    def test_full_capacity_is_allowed(self):
        plan = MODULE.build_plan(64, 64)
        self.assertEqual(plan["remaining_gib"], 0)

    def test_rejects_over_capacity(self):
        with self.assertRaises(ValueError):
            MODULE.build_plan(64, 65)

    def test_rejects_zero_or_negative_values(self):
        for available, requested in ((0, 1), (10, 0), (10, -1)):
            with self.subTest(available=available, requested=requested):
                with self.assertRaises(ValueError):
                    MODULE.build_plan(available, requested)

    def test_plan_is_non_destructive(self):
        plan = MODULE.build_plan(128, 32)
        self.assertFalse(plan["storage_modified"])
        self.assertFalse(plan["existing_distros_modified"])
        self.assertFalse(plan["boot_configuration_modified"])


if __name__ == "__main__":
    unittest.main()
