# UARMS database scripts

For a new computer, import only `00_xampp_setup.sql` as the initial one-file setup. It creates the 15-table `uarms` schema, fictional starter rows, demo users and `uarms_app`.

For the already configured student environment, do not re-import the base setup. Optionally import `04_presentation_demo_data.sql` after selecting `uarms` in phpMyAdmin. It adds fictional records for Faculty grade entry, Student registration and a graduation report demonstration without changing the standard BSC-CS 120-credit requirement.

Run `05_verify_database.sql` in phpMyAdmin to inspect database identity, table count, demo accounts and simple referential checks.

The separate `01_schema.sql`, `02_seed_demo_data.sql` and `03_create_application_user.sql` files form an alternate setup route; do not combine them with the one-file setup.
