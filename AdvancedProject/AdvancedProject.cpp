#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Player {
    string name;
    int score;
};

vector<Player> leaderboard;

void addOrUpdateScore(string name, int score) {
    for (auto& player : leaderboard) {
        if (player.name == name) {
            player.score += score; 
            return;
        }
    }
    leaderboard.push_back({ name, score }); 
}

// -- Search Players byScore 
void searchPlayerByScore() {
    int targetScore;
    cout << "Enter score to search: ";
    cin >> targetScore;
    // Sort leaderboard by score asc
    sort(leaderboard.begin(), leaderboard.end(), [](const Player& a, const Player& b) {
        return a.score < b.score;
        });
    int left = 0, right = (int)leaderboard.size() - 1;
    bool found = false;
    int mid = -1;
    while (left <= right) {
        mid = left + (right - left) / 2;
        if (leaderboard[mid].score == targetScore) {
            found = true;
            break;
        }
        else if (leaderboard[mid].score < targetScore) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    if (found) {
        cout << "Players with score " << targetScore << ":\n";
        // check right side from mid inclusive
        for (int i = mid; i < (int)leaderboard.size() && leaderboard[i].score == targetScore; ++i) {
            cout << leaderboard[i].name << " - " << targetScore << " pts\n";
        }
        // check left side from mid - 1
        for (int i = mid - 1; i >= 0 && leaderboard[i].score == targetScore; --i) {
            cout << leaderboard[i].name << " - " << targetScore << " pts\n";
        }
    }
    else {
        cout << "No players found with score " << targetScore << ".\n";
    }
}
// -- Search Players byName 

void searchPlayer() {
    string name;
    cout << "Enter player name to search: ";
    cin >> name;

    // Sort leaderboard by score desc
    sort(leaderboard.begin(), leaderboard.end(), [](const Player& a, const Player& b) {
        return a.score > b.score; // Sort by score in desc
        });

    // Sort by name for binary search
    sort(leaderboard.begin(), leaderboard.end(), [](const Player& a, const Player& b) {
        return a.name < b.name; // Sort by name in asc
        });

    int left = 0, right = (int)leaderboard.size() - 1;
    bool found = false;
    int mid = -1;

    // Binary search for the player byName
    while (left <= right) {
        mid = left + (right - left) / 2;
        if (leaderboard[mid].name == name) {
            found = true;
            break;
        }
        else if (leaderboard[mid].name < name) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    if (found) {
        // Calculate rank based on the score
        int rank = 1; // Start ranking from 1
        for (int i = 0; i < leaderboard.size(); ++i) {
            if (leaderboard[i].score > leaderboard[mid].score) {
                rank++;
            }
        }
        cout << "Player \"" << name << "\" found at rank: " << rank << "\n";
    }
    else {
        cout << "Player not found.\n";
    }
}
// -- Heap Sort 
void heapify(vector<Player>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left].score > arr[largest].score)
        largest = left;

    if (right < n && arr[right].score > arr[largest].score)
        largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<Player>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// -- Game 1: N-Queen ----------
bool isSafe(int row, int col, vector<string>& board, int n) {
    for (int i = 0; i < row; ++i)
        if (board[i][col] == 'Q') return false;

    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; --i, --j)
        if (board[i][j] == 'Q') return false;

    for (int i = row - 1, j = col + 1; i >= 0 && j < n; --i, ++j)
        if (board[i][j] == 'Q') return false;

    return true;
}

bool solveNQueen(int row, vector<string>& board, int n) {
    if (row == n) {
        cout << "One valid board solution:\n";
        for (auto& r : board) cout << r << endl;
        return true;
    }
    for (int col = 0; col < n; ++col) {
        if (isSafe(row, col, board, n)) {
            board[row][col] = 'Q';
            if (solveNQueen(row + 1, board, n)) return true;
            board[row][col] = '.';
        }
    }
    return false;
}

bool isValidNQueenSolution(const vector<string>& board, int n) {
    for (int row = 0; row < n; ++row) {
        int qCount = 0;
        for (int col = 0; col < n; ++col) {
            if (board[row][col] == 'Q') qCount++;
        }
        if (qCount != 1) return false; 
    }
    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < n; ++col) {
            if (board[row][col] == 'Q') {
                for (int r = 0; r < n; ++r) {
                    if (r != row && board[r][col] == 'Q')
                        return false;
                }
                for (int i = 1; row + i < n && col + i < n; ++i)
                    if (board[row + i][col + i] == 'Q')
                        return false;
                for (int i = 1; row - i >= 0 && col - i >= 0; ++i)
                    if (board[row - i][col - i] == 'Q')
                        return false;
                for (int i = 1; row + i < n && col - i >= 0; ++i)
                    if (board[row + i][col - i] == 'Q')
                        return false;
                for (int i = 1; row - i >= 0 && col + i < n; ++i)
                    if (board[row - i][col + i] == 'Q')
                        return false;
            }
        }
    }
    return true;
}

int playNQueen() {
    int n;
    cout << "Enter N (4-8 recommended): ";
    cin >> n;
    if (n < 4 || n > 8) {
        cout << "N should be between 4 and 8. Try again.\n";
        return 0;
    }

    vector<string> board(n, string(n, '.'));
    bool success = solveNQueen(0, board, n);
    if (!success) {
        cout << "No solution found for N=" << n << "\n";
        return 0;
    }

    cout << "Try to input your own solution for the " << n << "-Queens puzzle.\n";
    cout << "Input one row at a time as a string of length " << n << " with 'Q' for queen and '.' for empty.\n";
    vector<string> userBoard(n);
    bool validInput = true;
    for (int i = 0; i < n; ++i) {
        cout << "Row " << i + 1 << ": ";
        cin >> userBoard[i];
        if ((int)userBoard[i].size() != n) {
            cout << "Invalid row length. Expected " << n << " characters.\n";
            validInput = false;
            break;
        }
        for (char c : userBoard[i]) {
            if (c != 'Q' && c != '.') {
                cout << "Invalid character detected. Use only 'Q' or '.'\n";
                validInput = false;
                break;
            }
        }
        if (!validInput) break;
    }

    if (!validInput) {
        cout << "Invalid input. No points awarded.\n";
        return 0;
    }

    if (isValidNQueenSolution(userBoard, n)) {
        cout << "Congratulations! Your solution is correct.\n";
        return 10 * n; // 10 *n Points 
    }
    else {
        cout << "Sorry, your solution is incorrect.\n";
        return 0;
    }
}

// -- Game 2: LCS 
int lcs(string a, string b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i - 1] == b[j - 1])
                dp[i][j] = 1 + dp[i - 1][j - 1];
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
    return dp[n][m];
}

int playLCS() {
    string a, b;
    cout << "Enter first magic scroll: ";
    cin >> a;
    cout << "Enter second magic scroll: ";
    cin >> b;
    int score = lcs(a, b);
    cout << "LCS length: " << score << endl;
    return score * 10; // 10 points per matching char
}

// -- Leaderboard Menu ----
void showLeaderboard() {
    if (leaderboard.empty()) {
        cout << "Leaderboard is Empty, No one played yet!\n";
        return;
    }
    heapSort(leaderboard);
    reverse(leaderboard.begin(), leaderboard.end()); // High to Low
    cout << "---- Leaderboard ----\n";
    for (int i = 0; i < (int)leaderboard.size(); ++i)
        cout << i + 1 << ". " << leaderboard[i].name << " - " << leaderboard[i].score << " pts\n";
    cout << "----------------------\n";
}

int main() {
    cout << "Welcome to Our Game\n";
    while (true) {
        cout << "\n Puzzle Kingdom - Main Menu \n";
        cout << "1. Play N-Queens Defense (Backtracking)\n";
        cout << "2. Play Cipher Scrolls (DP)\n";
        cout << "3. Show Leaderboard (Heap Sort)\n";
        cout << "4. Search Player by Name\n";
        cout << "5. Search Player by Score\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        if (choice == 6) break;

        string player;
        int points = 0;

        switch (choice) {
        case 1:
            cout << "Enter your name: ";
            cin >> player;
            points = playNQueen();
            cout << "You earned " << points << " points!\n";
            if (points > 0)
                addOrUpdateScore(player, points);
            break;

        case 2:
            cout << "Enter your name: ";
            cin >> player;
            points = playLCS();
            cout << "You earned " << points << " points!\n";
            if (points > 0)
                addOrUpdateScore(player, points);
            break;

        case 3:
            showLeaderboard();
            break;

        case 4:
            searchPlayer();
            break;

        case 5:
            searchPlayerByScore();
            break;

        default:
            cout << "Invalid option.\n";
        }
    }

    cout << "Thank you for playing!\n";
    return 0;
}