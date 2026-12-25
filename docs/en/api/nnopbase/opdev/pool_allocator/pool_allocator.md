# pool\_allocator

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:41:02.720Z pushedAt=2026-12-01T08:17:17.497Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| MallocPtr(size_t size) | Allocates `size` bytes of memory from the memory pool. |
| FreePtr(void *block) | Deallocates the memory pointed to by block to the memory pool. |
| PoolAllocator() | Indicates the `PoolAllocator` constructor. |
| PoolAllocator(const PoolAllocator\<U\> &) | Indicates the `PoolAllocator` constructor for copying data. |
| allocate(size_t n) | Allocates `n` T-type memories from the memory pool. |
| deallocate(T *p, [[maybe_unused]] size_t n) | Deallocates the memory pointed to by `p` to the memory pool. `n` is the number of elements (unused). |
| construct(_Up *\_\_p,_Args &&...__args) | Calls the constructor of `_Up` with the given arguments `__args` at the address `__p`. |
| destroy(_Up *__p) | Calls the destructor of `__p`. |
