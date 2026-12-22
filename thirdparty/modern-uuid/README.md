# modern-uuid (vendored subset)

- Upstream: https://github.com/gershnik/modern-uuid
- Version: v2.5 (`008d03d9d749bab064add9c93a30f4aa249baa2c`)
- License: BSD-3-Clause (see `LICENSE`)

Only the UUID implementation and its shared clock/random support are vendored under
`inc/` and `src/`. The library is compiled directly into `rookie_base`; its headers and
types are private to the implementation and are not installed or exposed by public headers.
