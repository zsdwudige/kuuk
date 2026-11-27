# Graceful Labelings of Trees with Prescribed Pendant Multiplicities and Unsigned Difference Spectra Modulo 7, 9, and 11

**某数学专业学生**  
Northwest A&F University, Yangling, Shaanxi 712100, China

The manuscript gives two sufficient conditions for graceful labeling of trees with prescribed leaf attachments. It also proves an unsigned modular difference-spectrum theorem for all trees at moduli 7, 9, and 11, by induction using independently checked finite extension certificates. The general graceful tree conjecture remains open.

- [English manuscript](Graceful_Trees_English_Manuscript.pdf)
- [English–Chinese parallel edition](Graceful_Trees_Bilingual.pdf)
- [Computational supplement](verify.sh)

## Verification

Run `bash verify.sh` from the repository root. This uses a C++20 compiler, Python 3, Bash, and gzip. The verifier reads the witnesses and directly recomputes both vertex and edge multiplicities. It does not search for solutions.

| Modulus | Forest types | External assignments verified |
|---:|---:|---:|
| 7 | 115 | 1,288 |
| 9 | 719 | 38,274 |
| 11 | 4,766 | 701,712 |

To compile the manuscript from source, run `latexmk -xelatex english.tex` from the repository root. For the bilingual version use `bilingual.tex`. The source uses Latin Modern and Noto Serif CJK SC fonts.

## Contributions

某数学专业学生 formulated the research direction and proposed using parent–child relations, incidence and weighted adjacency matrices, and quiver arrows to study the recovery of vertex labels. ChatGPT (OpenAI) assisted with exploring constructions, developing proofs and counterexamples, implementing and running searches and certificate checks, locating literature, and drafting and editing the manuscript. The paper contains a fuller disclosure.
