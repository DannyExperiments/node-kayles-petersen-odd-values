# Six odd Petersen nimbers

Play normal Node-Kayles on the finite simple graph with vertices uᵢ,vᵢ indexed modulo n. Edges join uᵢ to uᵢ₊₁, vᵢ to vᵢ₊₂, and uᵢ to vᵢ. On each turn choose an available vertex and delete its closed neighborhood from the remaining graph. A player unable to move loses.

The Grundy value of the empty position is zero. For a nonempty set of available vertices S it is the least nonnegative integer absent from the values of all legal children S ∖ N[x]. The recursion terminates because every move removes x. Disconnected components are independent games, so their Grundy values combine by bitwise XOR.

Rotating the indices preserves edges and sends each outer vertex to any other outer vertex, and likewise on the inner ring. Thus the empty-board first move has two representatives. Write U,V for the values after playing u₀,v₀. Then the initial value is mex{U,V}.

| n | U | V | mex |
| ---: | ---: | ---: | ---: |
| 27 | 0 | 0 | 1 |
| 29 | 2 | 4 | 0 |
| 31 | 1 | 2 | 0 |
| 33 | 0 | 3 | 1 |
| 35 | 1 | 3 | 0 |
| 37 | 1 | 1 | 0 |

The exact U,V columns come from exhaustive direct mex in the submitted computation. The folio includes its source and frontier logs. Each spoke contributes at most one vertex to a play, since played vertices form an independent set. Every play has length at most n. Induction on height bounds every Grundy value by that height, so six bits suffice through n=37. The packed key uses up to 74 state bits and compares all of them even when hashes collide.

For an independent numerical test of the final column, adjoin a Nim heap of size k to a remaining board S. The sum is losing exactly when the Grundy value of S equals k. A losing sum has no move to another losing sum. The solver examines moves deleting a graph neighborhood and moves decreasing the heap, and uses XOR on disconnected positions. It tests k from zero upwards at both root children. The first k for which both tests fail is the root value. A cache hit requires full key equality. Replacing an entry permits recomputation without changing the recurrence.

At n=33 only an outer opening wins. At n=27 every opening wins. In the other four cases every opening allows the second player to win with perfect play. These six findings leave the odd-index sequence open beyond the computed range.
