#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <random>

using namespace std;

class Board{
  private:
    char cells[9];

  public:
    Board(){
      reset();
    }

    void reset(){
      for(int i = 0; i < 9; i++){
        cells[i] = ' ';
      }
    }

    void print() const{
      cout<< '\n';
      for(int i = 0; i < 9; i++){
        char shown = (cells[i] == ' ')? char('1' + i) : cells[i];
        cout << ' '<< shown<< ' ';
        if (i % 3 != 2){
          cout<<'|';
        }else if (i != 8){
          cout << "\n---+---+---\n";
        }
      }
      cout<<"\n\n";
    }

    bool isValidMove(int position)const{
      return position >= 1 && position <= 9 && cells[position - 1] == ' ';
    }

    bool placeMove(int position, char symbol){
      if (!isValidMove(position)){return false;}
      cells[position - 1] = symbol;
      return true;
    }

    char winner() const{
      const int lines [8][3] = {
          {0,1,2}, {3,4,5}, {6,7,8},
          {0,3,6}, {1,4,7}, {2,5,8},
          {0,4,8}, {2,4,6}
      };
      for(int i = 0; i < 8; i++){
        int a = lines[i][0], b = lines[i][1], c = lines[i][2];
        if (cells[a] != ' ' && cells[a] == cells[b] && cells[a] == cells[c]){return cells[a];} 
      }
      return ' ';
    }

    bool isFull() const {
      for(int i = 0; i < 9; i++){
        if(cells[i] == ' '){return false;}
      }
      return true;
    }
};

class Player{
  private:
    char symbol;
    string name;

  public:
    Player(char s, const string& n)
      :symbol(s), name(n)
    {

    }

    virtual ~Player() = default;
    char getSymbol() const { return symbol; }
    const string& getName()const {return name;}
    virtual int chooseMove(const Board& board) = 0;
};

class HumanPlayer: public Player{
  public:
    HumanPlayer(char s, const string& n) : Player(s, n){}

    int chooseMove (const Board& board) override {
      string input;
        while (true) {
            cout << getName() << " (" <<  getSymbol() <<"), choose 1-9 (0 to quit): ";
            if (!getline(cin, input)) return 0;
            istringstream stream(input);
            int position;
            char extra;
            if (stream >> position && !(stream >> extra)) {
                if (position == 0 || board.isValidMove(position)) return position;
            }
            cout << "Invalid move. Try again.\n";
          }
    }
};

class ComputerPlayer : public Player {
private:
    mt19937 rng;

protected:
    int randomMove(const Board& board) {
        vector<int> availableMoves;
        for (int i = 1; i <= 9; i++) {
            if (board.isValidMove(i)) availableMoves.push_back(i);
        }
        if (availableMoves.empty()) return 0;
        uniform_int_distribution<int> distribution(0, static_cast<int>(availableMoves.size()) - 1);
        return availableMoves[distribution(rng)];
    }

public:
    ComputerPlayer(char s, const string& n) : Player(s, n), rng(random_device{}()) {}
};

class EasyAI : public ComputerPlayer {
public:
    EasyAI(char s) : ComputerPlayer(s, "Computer (Easy)") {}
    int chooseMove(const Board& board) override {
        return randomMove(board);
    }
};

class MediumAI : public ComputerPlayer {
private:
    int findWinningMove(const Board& board, char symbol) const {
        for (int i = 1; i <= 9; i++) {
            Board test = board;
            if (test.placeMove(i, symbol) && test.winner() == symbol) return i;
        }
        return 0;
    }

public:
    MediumAI(char s) : ComputerPlayer(s, "Computer (Medium)") {}
    int chooseMove(const Board& board) override {
        int move = findWinningMove(board, getSymbol());
        if (move != 0) return move;
        char opponent = (getSymbol() == 'X') ? 'O' : 'X';
        move = findWinningMove(board, opponent);
        if (move != 0) return move;
        return randomMove(board);
    }
};

class HardAI : public ComputerPlayer {
private:
    int minimax(const Board& board, bool computerTurn, int depth) const {
        char me = getSymbol();
        char opponent = (me == 'X') ? 'O' : 'X';
        char result = board.winner();
        if (result == me) return 10 - depth;
        if (result == opponent) return depth - 10;
        if (board.isFull()) return 0;

        int best = computerTurn ? -100 : 100;
        for (int i = 1; i <= 9; i++) {
            if (!board.isValidMove(i)) continue;
            Board test = board;
            test.placeMove(i, computerTurn ? me : opponent);
            int score = minimax(test, !computerTurn, depth + 1);
            if (computerTurn && score > best) best = score;
            if (!computerTurn && score < best) best = score;
        }
        return best;
    }

public:
    HardAI(char s) : ComputerPlayer(s, "Computer (Hard)") {}
    int chooseMove(const Board& board) override {
        int bestMove = 0;
        int bestScore = -100;
        if (board.winner() != ' ') return 0;
        for (int i = 1; i <= 9; i++) {
            if (!board.isValidMove(i)) continue;
            Board test = board;
            test.placeMove(i, getSymbol());
            int score = minimax(test, false, 1);
            if (score > bestScore) {
                bestScore = score;
                bestMove = i;
            }
        }
        return bestMove;
    }
};


class Logic {
  private:
    Board board;
    int xWins = 0; int oWins = 0; int draws = 0;
    mt19937 rng {random_device{}()};

  public:
    bool playRound(Player& x, Player& o){
       board.reset();
          uniform_int_distribution<int> coin(0, 1);
        Player* current = (coin(rng) == 0) ? &x : &o;
        cout << "\n" << current->getName() << " (" << current->getSymbol() << ") goes first!\n";
        while (true) {
            board.print();
            int move = current->chooseMove(board);
            if (move == 0) return false;
            if (!board.placeMove(move, current->getSymbol())) continue;
            cout << current->getName() << " (" << current->getSymbol() << ") played " << move << '\n';

            char result = board.winner();
            if (result != ' ') {
                board.print();
                cout << current->getName() << " (" << result << ") wins!\n";
                if (result == 'X') xWins++;
                else oWins++;
                return true;
            }
            if (board.isFull()) {
                board.print();
                cout << "Draw!\n";
                draws++;
                return true;
            }
            current = (current == &x) ? &o : &x;
        }
    }

    void printScore(const Player& x, const Player& o) const {
        cout << "Score: " << x.getName() << " (X) = " << xWins << " | " << o.getName() << " (O) = " << oWins << " | Draws = " << draws << '\n';
    }
};

int main() {
    Logic game;
    string mode;
    cout << "TIC-TAC-TOE\n1. Human vs Human\n2. Human vs Computer\n";
    do {
        cout << "Choose mode (1 or 2): ";
        if (!getline(cin, mode)) return 0;
    } while (mode != "1" && mode != "2");

    string nameX, nameO = "Player 2";
    cout << "Enter Player 1 name (X): ";
    if (!getline(cin, nameX)) return 0;
    if (nameX.find_first_not_of(" \t\r") == string::npos) nameX = "Player 1";
    if (mode == "1") {
        cout << "Enter Player 2 name (O): ";
        if (!getline(cin, nameO)) return 0;
        if (nameO.find_first_not_of(" \t\r") == string::npos) nameO = "Player 2";
    }

    HumanPlayer x('X', nameX), humanO('O', nameO);
    EasyAI easy('O');
    MediumAI medium('O');
    HardAI hard('O');
    Player* opponent = &humanO;
    if (mode == "2") {
        string difficulty;
        cout << "\n1. Easy \n2. Medium \n3. Hard \n";
        do {
            cout << "Choose difficulty (1-3): ";
            if (!getline(cin, difficulty)) return 0;
        } while (difficulty != "1" && difficulty != "2" && difficulty != "3");
        if (difficulty == "1") opponent = &easy;
        else if (difficulty == "2") opponent = &medium;
        else opponent = &hard;
    }

    string again;
    do {
        if (!game.playRound(x, *opponent)) break;
        game.printScore(x, *opponent);
        do {
            cout << "Play again? (y/n): ";
            if (!getline(cin, again)) return 0;
        } while (again != "y" && again != "Y" && again != "n" && again != "N");
    } while (again == "y" || again == "Y");
    cout << "Thanks for playing!\n";
    return 0;
}
