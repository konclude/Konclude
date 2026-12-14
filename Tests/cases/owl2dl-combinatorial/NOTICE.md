# Notice

The `o2c-ce-*` and `o2c-cov-*` premise ontologies (`*.ofn`) and the expected answers of this suite come
from the owl2dl-combinatorial-tests suite by Johannes Mitschunas (Friedrich Schiller University Jena):

- <https://github.com/Krarilotus/owl2dl-combinatorial-tests> (commit `10ac17328604b4be7822f3bc9fb6432f476d2a52`, release 1.0.0)

Its test manifests and evidence are licensed under the Creative Commons Attribution 4.0 International
licence (CC BY 4.0, <https://creativecommons.org/licenses/by/4.0/>). The files here are changed: each
premise is reformatted with one axiom per line and starts with an origin comment
naming this repository, the commit, the tier, the ontology, the original test identifiers and the evidence
path, and the questions of one premise ontology are combined
into one OWLlink request (`*-request.xml`). The test identifiers of the original suite are listed in
`kt:sourceCase`; the Vampire 5.1.2 proofs and finite models that back the expected answers are under
`evidence/<tier>/<ontology>/` in the original repository.

Only the ontologies on which Konclude 29effde7 answered at least one question wrong, crashed or did not
finish are imported (556 of the 5 845 ontologies). The `o2c-extra-*` tests and the control ontology are
part of the Konclude test harness.
