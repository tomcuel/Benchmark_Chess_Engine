# Rapport de benchmark : sprt_speed2_vs_v1.2

## Résultat

| Métrique | Résultat |
|---|---:|
| Verdict | **Amélioration significative** |
| Écart Elo (nouvelle version − référence) | +229 [+186 ; +278] |
| Rapport de vraisemblance (LLR) | 2,95 (bornes -2,94 et 2,94) |
| Parties comptées | 208 |
| Victoires | 138 (66,3 %) |
| Nulles | 52 (25,0 %) |
| Défaites | 18 (8,7 %) |
| Score | 78,8 % |
| NPS moyen | 4 871 269 |
| Temps moyen de réflexion | 176 ms |
| Profondeur moyenne | 8,7 |

Le test séquentiel (SPRT) accepte l'hypothèse d'un gain : la nouvelle version est meilleure.

## Campagne

| Paramètre | Valeur |
|---|---|
| Date | 2026-12-28 12:17 |
| Mode | nouvelle version contre version de référence (SPRT) |
| Moteur | CleanedChess-speed2 |
| Version du moteur | speed2 (empreinte `67fb9056bc6c`) |
| Options du moteur | Hash = 64, OwnBook = true, BookPlies = 10 |
| Version de référence | v1.2 (empreinte `6bdda7815054`) |
| Options de la référence | Hash = 64, OwnBook = true, BookPlies = 10 |
| Hypothèses du SPRT | gain nul ou ≤ 0 Elo contre gain ≥ 10 Elo, risques 0.05 et 0.05 |
| Ouvertures | imposées aux deux versions (10 demi-coups tirés du livre), livre des moteurs coupé |
| Cadence | 8+0.08 (secondes + incrément par coup) |
| Parties prévues | 400 au maximum (arrêt du test séquentiel après 208) |
| Parties en parallèle | 4 |
| Fichier de configuration | `Benchmark/configs/experiments/sprt_speed2_vs_v1.2.json` |

## Résultats par adversaire

| Adversaire | Parties | V | N | D | Score | Avec les blancs | Avec les noirs | Écart Elo (IC 95 %) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| CleanedChess-v1.2 | 208 | 138 | 52 | 18 | 78,8 % | 83,5 / 104 | 80,5 / 104 | +229 [+186 ; +278] |

## Fins de partie

| Type | Parties |
|---|---:|
| arrêt par adjudication (gain) | 156 |
| nulle par répétition | 31 |
| arrêt par adjudication (nulle) | 11 |
| nulle par matériel insuffisant | 9 |
| nulle par la règle des 50 coups | 1 |

Aucune défaite technique du moteur testé (ni perte au temps, ni coup illégal, ni plantage).

## Performances de la recherche

Mesures relevées pendant les parties, sur les coups réfléchis (hors livre d'ouvertures) :

| Indicateur | Valeur |
|---|---:|
| Coups réfléchis | 11 214 |
| Coups tirés du livre | 0 |
| NPS moyen | 4 871 269 |
| Nœuds par coup | 458 048 |
| Profondeur moyenne | 8,7 |
| Temps moyen par coup | 176 ms |
| Occupation de la table de hachage | 51,1 % |

Mesures sur 10 positions fixes à profondeur 6 (commande `bench`). Le nombre de nœuds ne dépend que du code du moteur, pas de la machine :

| Indicateur | Valeur |
|---|---:|
| Nœuds explorés | 1 447 455 |
| dont recherche de quiescence | 1 145 311 (79,1 %) |
| Coupures alpha-bêta | 54 873 |
| Coupures dès le premier coup essayé | 81 % |
| Positions retrouvées dans la table de transposition | 12 032 |
| Temps | 296 ms |
| NPS | 4 890 050 |

Version de référence sur les mêmes positions : 1 445 569 nœuds (+0,1 % pour la nouvelle version), 1 094 299 NPS.

## Comparaison avec les campagnes précédentes

| Date | Campagne | Nouvelle version | Référence | Parties | Écart Elo | Verdict |
|---|---|---|---|---:|---:|---|
| 2026-11-16 22:07 | sprt_ttage_vs_hashmove | ttage | hashmove | 364 | +65 | Amélioration significative |
| 2026-11-16 22:38 | sprt_matescore_vs_ttage | matescore | ttage | 400 | +1 | Résultat non concluant |
| 2026-11-16 23:13 | sprt_speed_vs_matescore | speed | matescore | 209 | +132 | Amélioration significative |
| 2026-11-16 23:31 | sprt_kingshield_vs_speed | kingshield | speed | 400 | +23 | Résultat non concluant |
| 2026-11-17 00:05 | sprt_pstblend_vs_kingshield | pstblend | kingshield | 400 | +15 | Résultat non concluant |
| 2026-11-17 00:40 | sprt_pstblend_vs_speed | pstblend | speed | 600 | +44 | Amélioration significative |
| 2026-12-28 12:17 | sprt_speed2_vs_v1.2 (celle-ci) | speed2 | v1.2 | 208 | +229 | Amélioration significative |

## Fichiers

- `games.pgn` : toutes les parties, avec profondeur, temps, nœuds et NPS de chaque coup
- `summary.json` : les chiffres de ce rapport
- `campaign.json` : la configuration exacte de la campagne
- `fastchess_output.txt` : la sortie de Fastchess
