Understood.

Tighter version:

Build these wrappers to practice **ownership correctness**.

1. **`Fd`**
   - Owns one fd or `-1`.
   - Destructor closes.
   - Move transfers.
   - `release()` gives up ownership.
   - `reset()` replaces ownership safely.

2. **`Socket`**
   - Owns a socket through `Fd`.
   - Adds socket operations.
   - Teaches composition, not inheritance.

3. **`Epoll`**
   - Owns the epoll fd.
   - Watches other fds but does **not** own them.
   - Teaches ownership vs observation.

4. **`MMapRegion`**
   - Owns `(void* p, size_t n)`.
   - Destructor calls `munmap`.
   - Teaches that ownership may require multiple fields.

Core concepts:

- RAII
- move-only types
- destructor safety
- cleanup on failure
- ownership vs borrowing
- valid empty states
- syscall resource management

Main discipline:

For every class, always know:

What do I own?
What is empty?
What happens on move?
What happens on destruction?
Can cleanup fail?

That is the prep value.
