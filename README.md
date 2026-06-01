# Trading Platform - Plateforme de trading simulée

**Auteurs : MANACH & Marty**

Projet C++17 de finance quantitative simulant une plateforme de trading complète, depuis la lecture d'événements de marché jusqu'au reporting post-trade.

La simulation suit le cycle suivant :

```text
Signal -> Exécution -> Mise à jour portefeuille -> Reporting
```

## 1. Présentation du projet

Le programme lit un fichier CSV contenant des événements de carnet d'ordres (`ADD` et `REMOVE`). Ces événements alimentent un `OrderBook`, qui maintient les meilleurs niveaux bid/ask et génère des snapshots `MarketData`.

Les snapshots sont transmis à une stratégie de trading. La stratégie retourne un signal :

- `BUY`
- `SELL`
- `HOLD`

Si un signal d'achat ou de vente est produit, un ordre est envoyé au carnet pour tentative d'exécution. Les trades exécutés mettent à jour le portefeuille. En fin de simulation, le module de reporting affiche les métriques de performance.

## 2. Architecture

```text
+-------------------+
|   CSV Market Data |
+---------+---------+
          |
          v
+-------------------+       OrderAdd / OrderRemove
|  MarketDataFeed   | ------------------------------+
+-------------------+                               |
                                                    v
                                           +----------------+
                                           |   OrderBook    |
                                           | MatchingEngine |
                                           +-------+--------+
                                                   |
                                  MarketData snapshot
                                                   |
                                                   v
                                           +----------------+
                                           |   Strategy     |
                                           +-------+--------+
                                                   |
                                      BUY / SELL / HOLD
                                                   |
                                                   v
                                           +----------------+
                                           |   OrderBook    |
                                           |   tryMatch()   |
                                           +-------+--------+
                                                   |
                                                Trade
                                                   |
                                                   v
                                           +----------------+
                                           |   Portfolio    |
                                           |  Risk Manager  |
                                           +-------+--------+
                                                   |
                                                   v
                                           +----------------+
                                           |   Reporting    |
                                           +----------------+
```

## 3. Structure du dépôt


```text
.
├── CMakeLists.txt
├── README.md
├── data/
│   └── market_data.csv
├── include/
│   ├── MarketDataFeed.h
│   ├── OrderBook.h
│   ├── Strategy.h
│   ├── MeanReversionStrategy.h
│   ├── TrendFollowingStrategy.h
│   ├── Portfolio.h
│   └── Reporting.h
├── src/
│   ├── main.cpp
│   ├── MarketDataFeed.cpp
│   ├── OrderBook.cpp
│   ├── MeanReversionStrategy.cpp
│   ├── TrendFollowingStrategy.cpp
│   ├── Portfolio.cpp
│   └── Reporting.cpp
└── tests/
    └── tests.cpp
```


## 4. Build

Depuis la racine du projet :

```bash
mkdir build
cd build
cmake ..
make
```

## 5. Lancement

Lancer la simulation avec la stratégie par défaut, `MeanReversion` :

```bash
./trading_sim ../data/market_data.csv
```

Lancer la simulation avec la stratégie `TrendFollowing` :

```bash
./trading_sim ../data/market_data.csv trend
```


### Types d'événements

#### `OrderAdd`

Ajoute un ordre dans le carnet.

Champs utilisés :

- `timestamp`
- `order_id`
- `side` : `BID` ou `ASK`
- `price`
- `quantity`

#### `OrderRemove`

Supprime un ordre du carnet à partir de son `order_id`.

Champs utilisés :

- `timestamp`
- `order_id`

Si l'ordre à supprimer n'existe pas, le programme affiche un warning explicite.

## 7. Circulation des événements

1. `MarketDataFeed` lit une ligne du CSV.
2. Il transforme la ligne en événement `OrderAdd` ou `OrderRemove`.
3. L'événement est envoyé à `OrderBook`.
4. `OrderBook` met à jour le carnet.
5. `OrderBook` produit un snapshot `MarketData` contenant notamment :
   - `best_bid`
   - `best_ask`
   - `last_price`
   - `volume`
6. La stratégie reçoit ce snapshot.
7. La stratégie retourne un signal.
8. En cas de signal `BUY` ou `SELL`, un ordre est envoyé au matching engine.
9. Si l'ordre est exécuté, un `Trade` est transmis au `Portfolio`.
10. Le reporting final affiche les métriques.

## 8. Order Book et Matching Engine

Le carnet d'ordres maintient deux listes :

- les bids, triés par prix décroissant ;
- les asks, triés par prix croissant.

Le matching suit une logique de **price-time priority** :

1. le meilleur prix est prioritaire ;
2. à prix égal, l'ordre arrivé le plus tôt est prioritaire.

Le moteur supporte :

- les ordres `MARKET` ;
- les ordres `LIMIT` ;
- le matching tout-ou-rien ;
- la génération d'objets `Trade` à chaque exécution.

## 9. Gestion du risque et portefeuille

Le module `Portfolio` suit :

- le cash ;
- la position courante ;
- le P&L réalisé ;
- l'historique des trades.

Avant chaque exécution, un contrôle de risque est réalisé. Si la position maximale autorisée est dépassée, l'ordre est rejeté avec un message explicite.

## 10. Stratégies implémentées

### Mean Reversion

La stratégie `MeanReversionStrategy` utilise une logique de retour à la moyenne basée sur une fenêtre glissante.

Principe :

- calcul du prix mid : `(best_bid + best_ask) / 2` ;
- calcul de la moyenne et de l'écart-type ;
- achat si le prix passe sous la bande basse ;
- vente si le prix passe au-dessus de la bande haute.

Paramètres par défaut :

- `window = 20`
- `nstd = 2.0`

### Trend Following

La stratégie `TrendFollowingStrategy` utilise un croisement de moyennes mobiles.

Principe :

- moyenne courte ;
- moyenne longue ;
- signal `BUY` quand la moyenne courte passe au-dessus de la moyenne longue ;
- signal `SELL` quand la moyenne courte repasse en dessous.

Paramètres par défaut :

- `shortWindow = 5`
- `longWindow = 20`

## 11. Reporting

En fin de simulation, le programme affiche :

- le P&L total ;
- le P&L réalisé ;
- le nombre de trades ;
- la position finale ;
- le cash final ;
- le win rate ;
- le max drawdown ;
- le Sharpe ratio annualisé.

Un fichier `equity_curve.csv` est également généré.

## 12. Exemple de résultats

Résultats obtenus sur le jeu de données fourni (`data/market_data.csv`, 392 événements de marché).

### Stratégie Mean Reversion (par défaut)

```text
========================================
       RAPPORT DE SIMULATION
========================================
  P&L total:      -42.48
  P&L realise:    1.41
  Nb trades:      35
  Position:       -29
  Cash:           1002963.08
  Win rate:       50.00%
  Max Drawdown:   4.12
  Sharpe (ann.):  4.8822
========================================
```

La stratégie de retour à la moyenne déclenche beaucoup d'allers-retours (35 trades) et termine
avec une position courte ouverte (-29), d'où un P&L total légèrement négatif malgré un P&L réalisé positif.

### Stratégie Trend Following

```text
========================================
       RAPPORT DE SIMULATION
========================================
  P&L total:      5.66
  P&L realise:    5.66
  Nb trades:      8
  Position:       0
  Cash:           1000005.66
  Win rate:       100.00%
  Max Drawdown:   0.00
  Sharpe (ann.):  0.0000
========================================
```

Le suivi de tendance trade beaucoup moins (8 trades), clôture toutes ses positions (position finale 0)
et affiche sur ce jeu de données un win rate de 100 % avec un P&L positif et aucun drawdown.

### Courbe d'equity

Chaque simulation exporte l'évolution de la valeur du portefeuille dans `equity_curve.csv` :

```text
step,equity
0,999999.90
1,999999.97
2,1000000.14
3,1000000.31
4,1000001.05
...
```

### Robustesse

Le programme gère proprement les entrées invalides sans planter, avec un code de sortie non nul :

```text
$ ./trading_sim fichier_inexistant.csv
[ERREUR] MarketDataFeed: impossible d'ouvrir le fichier 'fichier_inexistant.csv'

$ ./trading_sim donnees_corrompues.csv
[ERREUR] MarketDataFeed ligne 3: side invalide 'FOOBAR' | contenu: 2,ADD,2,FOOBAR,xx
```

## 13. Tests

Les tests unitaires utilisent GoogleTest.

Depuis le dossier `build` :

```bash
./run_tests
```

Les tests doivent couvrir au minimum :

- le parsing du CSV ;
- l'ajout et la suppression d'ordres ;
- la priorité prix/temps ;
- le matching ;
- le contrôle de risque ;
- les métriques de reporting.

## 14. Ajouter une nouvelle stratégie

Pour ajouter une stratégie :

1. créer une classe qui hérite de `Strategy` ;
2. implémenter la méthode de réception des données de marché ;
3. retourner un signal `BUY`, `SELL` ou `HOLD` ;
4. ajouter les fichiers `.h` et `.cpp` correspondants ;
5. ajouter le `.cpp` dans `CMakeLists.txt` ;
6. ajouter le choix de la stratégie dans `main.cpp`.

Exemple de logique attendue :

```text
MarketData -> Strategy -> Signal -> Order -> Matching -> Trade
```

## 15. Gestion d'erreurs

Le projet utilise des exceptions avec des messages explicites pour les erreurs bloquantes, par exemple :

- fichier CSV introuvable ;
- ligne CSV malformée ;
- type d'événement inconnu ;
- side invalide ;
- prix ou quantité invalide.

Les anomalies non bloquantes, comme la suppression d'un ordre inexistant, sont signalées avec des warnings.
