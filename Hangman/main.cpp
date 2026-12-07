#include "Random.h"
#include <iostream>
#include <limits>
#include <string_view>
#include <vector>

namespace WordList {
const std::vector<std::string_view> words{"mystery",   "broccolli", "account",
                                          "almost",    "spaghetti", "opinion",
                                          "beautiful", "distance",  "luggage"};

std::string_view getRandomWord() {
  std::size_t length{words.size()};
  return words[Random::get<std::size_t>(0, length - 1)];
}
} // namespace WordList

class Session {
public:
  Session(std::string_view word)
      : m_word{word}, m_correct(26), m_guess(26), m_chances{6} {}
  std::string_view getWord() { return m_word; }

  void buildCorrect() {
    for (auto ch : m_word) {
      m_correct[static_cast<std::size_t>(ch % 32 - 1)] = 1;
    }
  }

  void saveAnswer(const char &ch) {
    m_guess[static_cast<std::size_t>(ch % 32 - 1)] = 1; // save user's guess
    if (m_correct[static_cast<std::size_t>(ch % 32 - 1)] == 0) {
      m_order.push_back(ch);
      m_chances -= 1;
    }
  }

  void displayState() {
    std::cout << "The word: ";
    for (auto ch : m_word) {
      if (m_guess[static_cast<std::size_t>(ch % 32 - 1)] == 1) {
        std::cout << ch;
      } else {
        std::cout << '_';
      }
    }
    std::cout << "  ";
    displayChances();
    std::cout << '\n';
  }

  bool correctAnswer() {
    for (auto ch : m_word) {
      if (m_guess[static_cast<std::size_t>(ch % 32 - 1)] == 0) {
        return false;
      }
    }
    return true;
  }

  void displayChances() {
    std::cout << "Wrong guesses: ";
    std::size_t totalGuess{m_order.size()};
    int remaining{6 - static_cast<int>(totalGuess)};
    for (int x{}; x < remaining; ++x) {
      std::cout << '+';
    }
    for (auto ch : m_order) {
      std::cout << ch;
    }
  }

  int getChances() { return m_chances; }

private:
  std::string_view m_word{};
  std::vector<int> m_correct;
  std::vector<int> m_guess;
  std::vector<char> m_order{};
  int m_chances{};
};

void ignoreLine() {
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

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

char getUserInput() {
  char input{};
  while (true) {
    std::cout << "Enter your next letter: ";
    std::cin >> input;
    if (clearFailedExtraction())
      continue;
    if (input < 'a' || input > 'z') {
      std::cout << "That wasn\'t a valid input. Try again.\n";
      continue;
    } else {
      break;
    }
  }
  std::cout << "You entered: " << input << "\n";
  return input;
}

int main() {
  std::string_view word{WordList::getRandomWord()};
  std::cout << "Welcome to C++ man (a varaint of Hangman)" << std::endl;
  std::cout << "To win: guess the word." << '\t' << "To lose: run out of pluses"
            << std::endl;
  std::cout << '\n';
  Session session{word};
  session.buildCorrect();
  session.displayState();
  std::cout << '\n';
  while (!session.correctAnswer() && session.getChances() > 0) {
    char input{getUserInput()};
    session.saveAnswer(input);
    session.displayState();
  }
  if (session.getChances() > 0) {
    std::cout << "You won!!!!!";
  } else {
    std::cout << "Your guy got hanged.......";
  }
  return 0;
}
