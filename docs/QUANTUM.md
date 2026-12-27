
Quantum module

Status: simulated. src/quantum.c prints Quantum module initialized (simulated) and otherwise does nothing yet.

What "quantum-ready" means for ULOS

The scheduler's time-slice is defined in terms of an abstract "quantum of
execution": a classical time slice today; a circuit-batch unit if QPU
scheduling is added later. The quantum module is the placeholder for that
scheduler policy.

Formal foundations

Complexity-theoretic context lives in the companion repository:
https://github.com/Dan13681989/p-vs-bqp

Planned milestone

A scheduling-policy interface that can be swapped at boot:

classical round-robin (current)
quantum-batch (future)
Non-goals (for now)

Running on actual quantum hardware.
Any QPU driver.
Files

src/quantum.c — module stub
src/quantum.h — public interface
