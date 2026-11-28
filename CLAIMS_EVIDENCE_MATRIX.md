# Claims and evidence

| Claim | Status | Evidence |
|---|---|---|
| Six odd-order root values, 27 through 37 | Computational, internally reviewed | The two opening classes exhaust all initial moves by rotation. Independent heap-equality replay tests every equality needed for each root mex. [Proof](proof/PROOF.md) · [Source and logs](verification/check.py) |
| Twelve opening values | Computational | The direct exhaustive mex solver records both children at each order. The heap computation verifies a subset of these equalities. [Solver](verification/direct_mex.cpp) · [Output](receipts/mex-frontier.log) |
| No earlier public values located at these six indices through 28 November 2026 | Literature search, qualified | The 2020 paper, official sequence, later recorded outputs and challenge discussions were compared. [References and search limits](audits/PRIORITY.md) |
| General odd-index formula | Open | The finite evaluations establish no general recurrence. |
