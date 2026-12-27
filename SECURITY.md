# Security Policy

## Scope

ULOS is a hobby kernel. There is no security boundary, no memory protection, no userland, and no filesystem permissions. The BCI and quantum modules are simulated — no neural hardware is touched.

## Reporting

If you find a genuine security issue, please open a [GitHub Security Advisory](https://github.com/Dan13681989/ULOS-FullFunctional/security/advisories/new) rather than a public issue. For a project of this scope, this is mostly ceremonial — a public issue is also fine.

## Known non-goals

- Memory isolation between tasks
- Sandboxing user code (there is no user code)
- Cryptography
- Securing the BCI or quantum modules (they are stubs)
