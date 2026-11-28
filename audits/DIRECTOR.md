# Computational review, 29 November 2026

**Passed for the six normal-play root values.** Each local C++ run started from the graph parameters and the heap table size. The solver received no expected value. The power-of-two table is an evictable memo, with an exact 128-bit comparison on retrieval. The local header substitutes standard C++ includes for the GNU umbrella header. The solver source itself is identical to the submitted file.

The control compared each subset of GP(5,2) and each of four heap targets to an unoptimized recursion, 4,096 comparisons in all. The fresh output and the archived direct-mex receipts agree in every root and in every opening equality the heap routine actually evaluated. The Python implementation independently reproduced the two zero opening values at 27 using exhaustive mex. Its receipts identify its exact coverage.

A separate code reviewer traced the two submitted primary algorithms. Another inspected the reproduction panel's independent decision code and tested its canonicalization on 11,120 positions. These implementation reviews found no loss of board state, false equality from hash collisions, or unsafe value truncation on the six graphs.

The submission contains raw frontier logs for both primary approaches. The original per-order logs of the third reviewer are absent from the submitted ZIP. Its decision-checker source is included here. The original review report was inspected separately. The reviewer froze a direct checker before examining the submissions and used it on 27 and 29. The later four orders used a separately written decision program after inspecting the submitted sources. Three separately implemented computations support the root sequence. Only the archived direct-mex frontier supplies all twelve exact opening values.

Original ZIP SHA-256: `443dc9ab9e3fbde8de7460b79e21a484c524e39e5a1a7b5c4a0a00ad1606c7f3`. All 45 listed files matched their checksums. Computational result, internally reviewed. A Lean certificate of the six full game values has not been produced.
