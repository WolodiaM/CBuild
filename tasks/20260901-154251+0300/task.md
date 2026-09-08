---
priority: 50
status: open
tags:
    - arena
---

# Proper arena

Use same datastructure as PoolAlloc.h. This would allow for arena to grow.

But this can allow to place allocated object into multiple places ('small alloc -> huge alloc -> small alloc' pattern). So allocation pattern would be much worse, so no easy rollback, maybe not worth it actually.