# Scope of the priority finding

Public search cutoff for the submitted claim is 28 November 2026. The director repeated searches on 29 November. No earlier public numerical evaluation of any of the six odd indices was located. Confidence is moderate for historical priority and high for the explicit OEIS table boundary.

Brown et al. report the twenty terms starting at n=5 and prove all even cases in Theorem 12. Their odd-index question is broader than these six computations. [Section 6](https://cs.uwaterloo.ca/journals/JIS/VOL23/Wong/wong24.pdf)

The OEIS b-file contains exactly the 22 rows 5 through 26. Its SHA-256 on refetch matched the submitted November 28 digest. The official data record and Max Fan's README give the same boundary. Fan's program explicitly requests larger odd cases, but the README and release listing do not give answers for the six indices. [OEIS b-file](https://oeis.org/A316533/b316533.txt) · [OEIS editorial source](https://github.com/oeis/oeisdata/blob/main/seq/A316/A316533.seq) · [Fan's repository](https://github.com/InnovativeInventor/node-kayles) · [Fan's loop](https://github.com/InnovativeInventor/node-kayles/blob/main/scripts/petersen_n_2.sh)

Benchmark PR 853 proposed the computation. PR 1073 claims lattice cells and explicitly excludes the Petersen extension. PR 1095 places the remaining odd frontier at 27. GitHub issue/PR searches through the cutoff found those three items for the sequence identifier. See the query receipts in this directory. [PR 853](https://github.com/elder-plinius/V3R1T4S/pull/853) · [PR 1073](https://github.com/elder-plinius/V3R1T4S/pull/1073) · [PR 1095](https://github.com/elder-plinius/V3R1T4S/pull/1095)

The mathematical contribution under review is a finite extension of a numerical sequence. Earlier work supplies the graph family, game, root symmetry and even-index theorem. The grid results in the submitted packet were already public. Unindexed or private computations could predate these results.

A separate literature reviewer checked later work on level-regular trees and the game Toggle. The original benchmark lists the odd Petersen frontier. [Benchmark statement](https://github.com/elder-plinius/V3R1T4S/blob/main/known-unknowns/graphs-games-automata/node-kayles-lattices-petersen-a316632-a316533.md) · [Tree paper](https://arxiv.org/abs/2512.24221) · [Toggle paper](https://arxiv.org/abs/2411.08247)
