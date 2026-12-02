#include "Random.h"
#include <cstdlib> // for std::exit
#include <iostream>
#include <limits> // for std::numeric_limits


// Discards everything left on the current input line.
void ignoreLine() {
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Returns true if the last extraction failed (and puts std::cin back to
// normal). Exits the program if the input stream was closed (e.g. Ctrl+D).
bool clearFailedExtraction() {
  if (!std::cin) {
    if (std::cin.eof()) {
      std::exit(0);
    }
    std::cin.clear();
    ignoreLine();
    return true;
  }
  return false;
}

// Returns true if there is leftover input on the line (e.g. "abc" in "43abc").
bool hasUnextractedInput() {
  return !std::cin.eof() && std::cin.peek() != '\n';
}

// Keeps asking until the user enters a whole number between min and max.
int getGuess(int count, int min, int max) {
  while (true) {
    std::cout << "Guess #" << count << ": ";
    int guess{};
    std::cin >> guess;

    // Check the stream first: guess can't be trusted until we know the read
    // worked.
    if (clearFailedExtraction()) {
      std::cerr << "Please enter a valid integer.\n";
      continue;
    }
    if (hasUnextractedInput()) {
      ignoreLine();
      std::cerr << "Please enter a number only.\n";
      continue;
    }
    if (guess < min || guess > max) {
      std::cerr << "Please enter a number between " << min << " and " << max
                << ".\n";
      continue;
    }

    return guess;
  }
}

// Plays one game of Hi-Lo.
void playHiLo(int guesses, int min, int max) {
  std::cout << "Let's play a game. I'm thinking of a number between " << min
            << " and " << max << ". You have " << guesses
            << " tries to guess what it is.\n";
  int number{Random::get(min, max)};

  for (int count{1}; count <= guesses; ++count) {
    int guess{getGuess(count, min, max)};

    if (guess > number) {
      std::cout << "Your guess is too high.\n";
    } else if (guess < number) {
      std::cout << "Your guess is too low.\n";
    } else {
      std::cout << "Correct! You win!\n";
      return;
    }
  }

  std::cout << "Sorry, you lose. The correct number was " << number << ".\n";
}

// Keeps asking until the user enters y or n. Returns true for y.
bool playAgain() {
  while (true) {
    std::cout << "Would you like to play again (y/n)? ";
    char ch{};
    std::cin >> ch;

    if (clearFailedExtraction()) {
      continue;
    }
    if (hasUnextractedInput()) {
      ignoreLine();
      std::cerr << "Please enter y or n.\n";
      continue;
    }

    if (ch == 'y') {
      return true;
    }
    if (ch == 'n') {
      return false;
    }
    std::cerr << "Please enter y or n.\n";
  }
}

int main() {
  constexpr int guesses{7};
  constexpr int min{1};
  constexpr int max{100};

  do {
    playHiLo(guesses, min, max);
  } while (playAgain());

  std::cout << "Thank you for playing.\n";
  return 0;
}
