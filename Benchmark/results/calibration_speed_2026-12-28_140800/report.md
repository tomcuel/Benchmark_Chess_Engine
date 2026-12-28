# Rapport de benchmark : calibration_speed

## Résultat

| Métrique | Résultat |
|---|---:|
| Elo estimé (intervalle de confiance à 95 %) | 2198 ± 62 |
| Parties comptées | 300 |
| Victoires | 164 (54,7 %) |
| Nulles | 18 (6,0 %) |
| Défaites | 118 (39,3 %) |
| Score | 57,7 % |
| NPS moyen | 5 302 843 |
| Temps moyen de réflexion | 174 ms |
| Profondeur moyenne | 8,2 |

## Campagne

| Paramètre | Valeur |
|---|---|
| Date | 2026-12-28 14:08 |
| Mode | moteur contre Stockfish bridé |
| Moteur | CleanedChess |
| Version du moteur | 1.2 + speed (empreinte `67fb9056bc6c`) |
| Options du moteur | Hash = 64, OwnBook = true, BookPlies = 10 |
| Adversaire | Stockfish avec `UCI_LimitStrength` (Threads = 1, Hash = 16) |
| Paliers | 1600, 1800, 2000, 2200, 2400, 2600 |
| Cadence | 8+0.08 (secondes + incrément par coup) |
| Parties prévues | 300 |
| Parties en parallèle | 4 |
| Fichier de configuration | `Benchmark/configs/calibration_speed.json` |

## Résultats par adversaire

| Adversaire | Parties | V | N | D | Score | Avec les blancs | Avec les noirs | Écart Elo (IC 95 %) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| SF1600 | 50 | 47 | 1 | 2 | 95,0 % | 23,0 / 25 | 24,5 / 25 | +512 [+368 ; +∞] |
| SF1800 | 50 | 37 | 3 | 10 | 77,0 % | 20,0 / 25 | 18,5 / 25 | +210 [+114 ; +349] |
| SF2000 | 50 | 28 | 4 | 18 | 60,0 % | 17,0 / 25 | 13,0 / 25 | +70 [−21 ; +173] |
| SF2200 | 50 | 28 | 3 | 19 | 59,0 % | 15,0 / 25 | 14,5 / 25 | +63 [−29 ; +166] |
| SF2400 | 50 | 17 | 3 | 30 | 37,0 % | 12,5 / 25 | 6,0 / 25 | −92 [−200 ; −0] |
| SF2600 | 50 | 7 | 4 | 39 | 18,0 % | 3,0 / 25 | 6,0 / 25 | −263 [−422 ; −165] |

Elo estimé avec les blancs : 2232 ± 88. Avec les noirs : 2164 ± 86.

L'Elo global est le classement qui rend la somme des scores attendus égale à la somme des scores obtenus, tous paliers confondus. Il dépend de la cadence, de la machine et de l'étalonnage de Stockfish bridé : ce n'est pas un classement officiel.

## Fins de partie

| Type | Parties |
|---|---:|
| arrêt par adjudication (gain) | 256 |
| mat | 26 |
| nulle par matériel insuffisant | 7 |
| arrêt par adjudication (nulle) | 5 |
| nulle par répétition | 4 |
| nulle par la règle des 50 coups | 2 |

Aucune défaite technique du moteur testé (ni perte au temps, ni coup illégal, ni plantage).

## Performances de la recherche

Mesures relevées pendant les parties, sur les coups réfléchis (hors livre d'ouvertures) :

| Indicateur | Valeur |
|---|---:|
| Coups réfléchis | 15 885 |
| Coups tirés du livre | 600 |
| NPS moyen | 5 302 843 |
| Nœuds par coup | 510 813 |
| Profondeur moyenne | 8,2 |
| Temps moyen par coup | 174 ms |
| Occupation de la table de hachage | 54,0 % |

Mesures sur 10 positions fixes à profondeur 6 (commande `bench`). Le nombre de nœuds ne dépend que du code du moteur, pas de la machine :

| Indicateur | Valeur |
|---|---:|
| Nœuds explorés | 1 447 455 |
| dont recherche de quiescence | 1 145 311 (79,1 %) |
| Coupures alpha-bêta | 54 873 |
| Coupures dès le premier coup essayé | 81 % |
| Positions retrouvées dans la table de transposition | 12 032 |
| Temps | 300 ms |
| NPS | 4 824 850 |

## Comparaison avec les campagnes précédentes

| Date | Campagne | Version | Cadence | Parties | Elo estimé | NPS moyen | Nœuds du bench |
|---|---|---|---|---:|---:|---:|---:|
| 2026-11-16 20:03 | calibration | 1.0 | 8+0.08 | 118 | 1673 ± 89 | 660 152 | 4 496 502 |
| 2026-11-17 01:31 | calibration_v1.2 | 1.2 | 8+0.08 | 293 | 1983 ± 63 | 1 361 442 | 1 445 569 |
| 2026-11-17 02:22 | quick | 1.2 | 2+0.02 | 20 | 1849 ± 177 | 1 284 581 | 578 458 |
| 2026-12-28 14:08 | calibration_speed (celle-ci) | 1.2 + speed | 8+0.08 | 300 | 2198 ± 62 | 5 302 843 | 1 447 455 |

Par rapport à « calibration_v1.2 » (2026-11-17 01:31, même cadence) : +215 Elo, marge combinée ± 88 (écart significatif). Pour comparer deux versions, le mode SPRT est plus précis.

## Fichiers

- `games.pgn` : toutes les parties, avec profondeur, temps, nœuds et NPS de chaque coup
- `summary.json` : les chiffres de ce rapport
- `campaign.json` : la configuration exacte de la campagne
- `fastchess_output.txt` : la sortie de Fastchess
