#include <iostream>
using namespace std;

int main() {
    char b[3][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'}};
    char p = 'X';
    int move;
    for (int turn = 0; turn < 9; turn++) {
        for (int i = 0; i < 3; i++)
            cout << b[i][0] << " " << b[i][1] << " " << b[i][2] << "\n";
        cout << "Player " << p << " enter 1-9: ";
        cin >> move;
        int r = (move - 1) / 3, c = (move - 1) % 3;
        b[r][c] = p;
        if ((b[0][0]==p&&b[0][1]==p&&b[0][2]==p) || (b[1][0]==p&&b[1][1]==p&&b[1][2]==p)) {
            cout << p << " wins!\n";
            return 0;
        }
        p = (p == 'X') ? 'O' : 'X';
    }
    cout << "Draw\n";
    return 0;
}