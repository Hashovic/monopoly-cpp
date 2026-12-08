# Monopoly in C++

Here is the implementation of the popular <a href="https://en.wikipedia.org/wiki/Monopoly_(game)">Monopoly game</a> written in C++. This project isn't entirely complete (as will be explained below)
but the CLI version works without any known issues.

The project is split into three main categories. The first is the `engine`, the second is the `cli` and the third is the `gui`. The engine and the CLI are for the most part complete while the GUI is
still early in development. The `controller` directory houses the controllers used for a human player and the simple heuristic player used in the CLI.

## Engine

### Game + Board

This is the where the game logic is implemented. The `Game` class is where most of the action happens. At a high level, on each player's turn, the `Game` object returns a list of legal actions that the active
player can perform. This can be rolling the dice, ending your turn, building a house, trading with another player, etc. Each action the player chooses goes through the `step` method of the Game class.
This method first checks to see whether or not the action is legal. If it is, then it updates the game state based on the action taken. Some actions can have payloads. These payloads may be an integer
amount (for money amounts), trade offers, a tradeable card, etc. The actual state of the board is housed in the `Board` class. This is where the actual cards and community chest cards are stored along,
with ownership.

After the player ends their turn, the move goes onto the next player. Some actions may require a player's input when it isn't their turn. For example, if you propose a trade, the recipient will temporarily
become the active player for that round (the auxiliary player).

### Cards + Community

Each different type of card is placed inside of a `Cards` directory. Each of the individual cards are children classes to the parent `Card` class. Inside of `Board`, I store `Card` objects and I call
over-ridden virtual methods from the Card class to have unique behavior occur for each type of card. This makes the implementation in `Board` very simple. All I do in `Board` is call `card.resolve` and
the card changes the state accordingly. This may be collecting rent if a player landed on another player's property or, in the case of the `GoJail` card, it may send you to jail.

You may notice that I only include Community chest cards for this implementation. In a typical monopoly board there are community chest cards along with chance cards.
I did this to reduce the overall complexity of the program as there isn't a very large difference between the two types of card. Although I only have community chest cards, this group of cards actually includes all of the
community chest cards as well as the chance cards, so the chance cards are not being removed, they are just combining with the community chest cards.

For the implementation of the community chest, I use a very similar setup to the cards. I have a single parent with a virtual method and I have the children of this class implement this method in their
own ways.

### Player

The `Player` class is where the state and methods of each player is stored. This class is used no matter the controller controlling the movement (human vs. heuristic).

### ActionResult

You may notice an `ActionResult` class sprinkled around the project. This is used to give feedback after any action is taken. If a player rolled the dice, the `ActionResult` stores a string showing
the dice rolls on that turn. If they were doubles, it adds an extra string, etc. I chose to do it this way to remove the dependency of the engine on the CLI. I wanted to completely separate the two
to make it much easier to implement the GUI along with possible headless play in the future. If I were to log these outputs to the console, the GUI wouldn't be able to access them and it may make headless
play a lot slower as I need to stream output to the console.

## CLI

The CLI class simply chooses the active player, assigns the proper controller to the player and then allows the player to play a turn. At the end of each turn, it outputs the player's actions in the
console. A sample of the output is shown below:

<p align="center">
  <img src="sample_cli_output.png" alt="image of some console output" width="600"/>
</p>

### Controllers
You can choose from either human controllers or heuristic controllers for the players of CLI. Currently, I have it set up so that there is one human player and three heuristic players.

The human controller prompts for an input like this:

<p align="center">
  <img src="sample_cli_prompt.png" alt="image of cli prompt" width="80%"/>
</p>

The human behind the controller than chooses one of the actions available and plays through their turns until they choose to end their turn. This can change as the legal actions available to you change.
The heuristic controller doesn't need external input so it simply
chooses from the available actions on its own. Currently, the heuristic controller is very simple. It will always purchase a card if it lands on it, will always accept any trade (even unfair ones) and
that's really it for now. I have another project where I implement <a href="https://github.com/Hashovic/neat-double-pole/tree/main">the NEAT algorithm</a> to evolve a neural network. If I return to
this project in the future, I might try to implement NEAT to make an actually competitive opponent.

### Runner

As mentioned above, the `Runner` may be used in the future to implement the headless play of the neural networks in a tournament style. It is currently empty.

## GUI

The GUI is still in the early stages of development. Currently I am able to get some of the state of the board and show all the information on any card you click. Here is a snapshot of the current
progress:

<p align="center">
  <img src="sample_gui_output.png" alt="image of the GUI output" width="600"/>
</p>

## Conclusion

This project was initially going to be a submission for a final project in an introduction to C++ course in my university. I later learned that more of the advanced features in C++ are not allowed so
I started a new project instead 😅. However, I found that the knowledge I gained making this project was most definitely not wasted. I learned about inheritance, vectors, unique pointers, reference
variables, virtual methods and many more c++ programming patterns that I would have never learned if I hadn't done this project. Feel free to try it out yourself.
This was made on Linux using C++23 and Cmake to compile the CLI. The GUI uses a library called <a href="https://openframeworks.cc">Openframeworks</a> so you would need to install that in order to
compile the GUI (it's still not completed though!).
The `CMAKELists.txt` is included as well. Thank you for checking this project out!
