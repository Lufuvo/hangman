#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

class Hangman
{
private:

    // Game variables
    string secretWord;
    string guessedWord;
    string guessedLetters;

    int lives;
    int gamesPlayed;
    int gamesWon;
    int gamesLost;

    // Word arrays
    string easyWords[5] = {
        "apple", "house", "water", "horse", "sword"
    };

    string mediumWords[5] = {
        "dragon", "castle", "knight", "wizard", "kingdom"
    };

    string hardWords[5] = {
        "necromancer", "civilisation", "architecture",
        "enchantment", "blacksmith"
    };

public:

    // Constructor
    Hangman()
    {
        lives = 6;
        gamesPlayed = 0;
        gamesWon = 0;
        gamesLost = 0;
    }

    // Validate menu input
    int getChoice(int maximum)
    {
        string input;

        while (true)
        {
            cout << "Enter your choice: ";

            if (!(cin >> input))
            {
                throw string("Input closed.");
            }

            try
            {
                if (input.length() != 1)
                {
                    throw 1;
                }

                if (input[0] < '1' || input[0] > '9')
                {
                    throw 1;
                }

                int choice = input[0] - '0';

                if (choice > maximum)
                {
                    throw 1;
                }

                return choice;
            }

            catch (int error)
            {
                cout << "Invalid choice. Try again.\n";
            }
        }
    }

    // Display game rules
    int displayRules()
    {
        cout << "\n============================\n";
        cout << "         GAME RULES\n";
        cout << "============================\n";

        cout << "1. Guess the hidden word.\n";
        cout << "2. Enter one lowercase letter at a time.\n";
        cout << "3. You have six lives.\n";
        cout << "4. Incorrect guesses cost one life.\n";
        cout << "5. Repeated guesses do not cost lives.\n";
        cout << "6. Reveal the entire word to win.\n";

        return 0;
    }

    // Select a random word
    string selectWord(int difficulty)
    {
        int index = rand() % 5;

        if (difficulty == 1)
        {
            return easyWords[index];
        }
        else if (difficulty == 2)
        {
            return mediumWords[index];
        }
        else
        {
            return hardWords[index];
        }
    }

    // Display Hangman drawing
    int displayHangman()
    {
        cout << "\n";
        cout << "  +---+\n";
        cout << "  |   |\n";

        if (lives <= 5)
        {
            cout << "  O   |\n";
        }
        else
        {
            cout << "      |\n";
        }

        if (lives == 4)
        {
            cout << "  |   |\n";
        }
        else if (lives == 3)
        {
            cout << " /|   |\n";
        }
        else if (lives <= 2)
        {
            cout << " /|\\  |\n";
        }
        else
        {
            cout << "      |\n";
        }

        if (lives == 1)
        {
            cout << " /    |\n";
        }
        else if (lives == 0)
        {
            cout << " / \\  |\n";
        }
        else
        {
            cout << "      |\n";
        }

        cout << "      |\n";
        cout << "=========\n";

        return 0;
    }

    // Display the player's progress
    int displayProgress()
    {
        displayHangman();

        cout << "\nWord: ";

        for (int i = 0; i < guessedWord.length(); i++)
        {
            cout << guessedWord[i] << " ";
        }

        cout << "\nLives remaining: " << lives;
        cout << "\nGuessed letters: " << guessedLetters;
        cout << "\n";

        return 0;
    }

    // Check whether a letter was already guessed
    bool alreadyGuessed(char letter)
    {
        for (int i = 0; i < guessedLetters.length(); i++)
        {
            if (guessedLetters[i] == letter)
            {
                return true;
            }
        }

        return false;
    }

    // Validate letter input
    char getLetter()
    {
        string input;

        while (true)
        {
            cout << "\nEnter a letter: ";

            if (!(cin >> input))
            {
                throw string("Input closed.");
            }

            if (input.length() != 1)
            {
                cout << "Enter only one letter.\n";
            }
            else if (input[0] < 'a' || input[0] > 'z')
            {
                cout << "Enter a lowercase letter from a to z.\n";
            }
            else if (alreadyGuessed(input[0]))
            {
                cout << "You already guessed that letter.\n";
            }
            else
            {
                return input[0];
            }
        }
    }

    // Check the player's guess
    bool checkGuess(char letter)
    {
        bool correct = false;

        guessedLetters = guessedLetters + letter;

        for (int i = 0; i < secretWord.length(); i++)
        {
            if (secretWord[i] == letter)
            {
                guessedWord[i] = letter;
                correct = true;
            }
        }

        return correct;
    }

    // Main gameplay
    int playGame()
    {
        cout << "\n============================\n";
        cout << "      SELECT DIFFICULTY\n";
        cout << "============================\n";

        cout << "1. Easy\n";
        cout << "2. Medium\n";
        cout << "3. Hard\n";
        cout << "4. Return to Main Menu\n";

        int difficulty = getChoice(4);

        if (difficulty == 4)
        {
            return 0;
        }

        // Reset game variables
        lives = 6;
        guessedLetters = "";
        guessedWord = "";

        secretWord = selectWord(difficulty);

        // Hide the secret word
        for (int i = 0; i < secretWord.length(); i++)
        {
            guessedWord = guessedWord + "_";
        }

        // Gameplay loop
        while (lives > 0 && guessedWord != secretWord)
        {
            displayProgress();

            char letter = getLetter();

            if (checkGuess(letter))
            {
                cout << "\nCorrect guess!\n";
            }
            else
            {
                lives--;
                cout << "\nIncorrect guess!\n";
            }
        }

        // Display final result
        displayProgress();

        gamesPlayed++;

        if (guessedWord == secretWord)
        {
            cout << "\nCongratulations! You won!\n";
            gamesWon++;
        }
        else
        {
            cout << "\nGame Over! You lost!\n";
            gamesLost++;
        }

        cout << "The secret word was: " << secretWord << "\n";

        return 0;
    }

    // Display player statistics
    int displayStatistics()
    {
        cout << "\n============================\n";
        cout << "      PLAYER STATISTICS\n";
        cout << "============================\n";

        cout << "Games played: " << gamesPlayed << "\n";
        cout << "Games won:    " << gamesWon << "\n";
        cout << "Games lost:   " << gamesLost << "\n";

        double winRate = 0;

        if (gamesPlayed > 0)
        {
            winRate = gamesWon * 100.0 / gamesPlayed;
        }

        cout << "Win rate:     " << winRate << "%\n";

        return 0;
    }

    // Main menu
    int mainMenu()
    {
        int choice;

        do
        {
            cout << "\n============================\n";
            cout << "          HANGMAN\n";
            cout << "============================\n";

            cout << "1. Play Game\n";
            cout << "2. Game Rules\n";
            cout << "3. Player Statistics\n";
            cout << "4. Exit\n\n";

            choice = getChoice(4);

            switch (choice)
            {
            case 1:
                playGame();
                break;

            case 2:
                displayRules();
                break;

            case 3:
                displayStatistics();
                break;

            case 4:
                cout << "\nThank you for playing!\n";
                break;
            }

        } while (choice != 4);

        return 0;
    }
};

// Main function
int main()
{
    // Initialise random number generation
    srand(time(0));

    try
    {
        Hangman game;

        game.mainMenu();
    }
    catch (string error)
    {
        cout << "\n" << error << "\n";

        return 1;
    }

    return 0;
}