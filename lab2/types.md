| **Entity** | **Type**        | **Role**                  | **Attributes** | **Operations** |
| ---------- | --------------- | ------------------------- | -------------- | -------------- |
| Name       | class/interface | description of the entity | class fields   | class methods  |
|            |                 |                           |                |                |
|            |                 |                           |                |                |
|            |                 |                           |                |                |
|            |                 |                           |                |                |

| Entity          | Type      | Role                                               | Attributes                                                 | Operations                                                                            |
| --------------- | --------- | -------------------------------------------------- | ---------------------------------------------------------- | ------------------------------------------------------------------------------------- |
| PokerApp        | class     | Приложение Poker на мобильных платформах.          | -                                                          | + start(): void`<br>` + end(): void                                                   |
| GameEngine      | class     | Управляет игровой логикой и процессом.             | players: vector<Player\*>`<br>` deck: Deck `<br>` pot: int | + dealCards(): void`<br>` + calculatePot(): void `<br>` + determineWinner(): Player\* |
| Player          | class     | Представляет игрока в игре.                        | name: string`<br>` hand: Hand `<br>` chips: int            | + bet(int amount): void`<br>` + fold(): void `<br>` + winPot(int amount): void        |
| Hand            | class     | Представляет руку игрока.                          | cards: vector<Card\*>                                      | + addCard(Card* card): void`<br>` + discardCard(Card* card): void                     |
| Card            | class     | Представляет игральную карту.                      | suit: Suit`<br>` rank: Rank                                | -                                                                                     |
| Deck            | class     | Представляет колоду игральных карт.                | cards: vector<Card\*>                                      | + shuffle(): void`<br>` + drawCard(): Card\*                                          |
| UI              | class     | Отвечает за интерфейс пользователя.                | -                                                          | + displayMessage(string message): void`<br>` + getUserInput(): string                 |
| GameManager     | class     | Контролирует игровой процесс.                      | -                                                          | + startGame(): void`<br>` + endGame(): void                                           |
| Pot             | class     | Управляет банком фишек в игре.                     | amount: int                                                | + addChips(int amount): void`<br>` + distributePot(): void                            |
| Suit            | class     | Представляет масть игральной карты.                | -                                                          | -                                                                                     |
| Rank            | class     | Представляет ранг игральной карты.                 | -                                                          | -                                                                                     |
| PlayerInterface | interface | Определяет интерфейс для взаимодействия с игроком. | -                                                          | + notify(string message): void                                                        |
