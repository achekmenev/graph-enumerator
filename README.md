# graph-enumerator

The program enumerates all graphs up to isomorphism with a given number of vertices with given valence. E.g. there are two graphs with 3 vertices of valence 1 and 1 vertex with valence 3:

![Sample output](<examples/(0 3 0 1)/(0 3 1 4 2 5) aut = 6.svg>)
![Sample output](<examples/(0 3 0 1)/(0 1 2 3 4 5) aut = 4.svg>)

It also finds the order of their group of automorphisms.

Then it optionally calls [Graphviz](https://graphviz.org/) to visualize the resulting graphs.

## Usage

Usage:

```bash
grenum <vertex_valence> [skip_graphs] [graphviz_options] [-c]
```
E.g.
```bash
grenum -v "0 3 0 1" -s dlm -g wc -c
```
will
* enumerate graphs with 3 vertices with valence 1 and 1 vertex with valence (-v "0 3 0 1", -v can be skipped),
* skip (-s) disconnected (d) graphs with loops (l) and multiedges (m),
* write files for Graphviz (-g w) and will call Graphviz to make svg pictures (c),
* will print completeness info during process.

## Examples

### Graphs with 2 vertices of valence 3

```bash
grenum "0 0 0 2" -g wc
```

![Sample output](<examples/(0 0 0 2)/(0 1 2 3 4 5) aut = 8.svg>)
![Sample output](<examples/(0 0 0 2)/(0 3 1 4 2 5) aut = 12.svg>)

### Connected graphs without loops and multiple edges, which have 2 vertices of valence 4 and 4 vertices of valence 3

```bash
grenum "0 0 0 4 2" -s dlm -g wc -c
```

![Sample output](<examples/(0 0 0 4 2) without disconnected, loops, multi-edges/(0 3 1 6 2 12 4 9 5 16 7 13 8 17 10 14 11 18 15 19) aut = 2.svg>)
![Sample output](<examples/(0 0 0 4 2) without disconnected, loops, multi-edges/(0 3 1 6 2 9 4 12 5 16 7 13 8 17 10 14 11 18 15 19) aut = 12.svg>)
![Sample output](<examples/(0 0 0 4 2) without disconnected, loops, multi-edges/(0 3 1 12 2 16 4 13 5 17 6 9 7 14 8 18 10 15 11 19) aut = 16.svg>)

## Relevant reading

Section 3.4 of "Lectures on Batalin-Vilkovisky formalism and its applications in topological quantum field theory" by Pavel Mnev: https://arxiv.org/abs/1707.08096

## Possible improvements

Add colored vertices and edges, oriented edges.