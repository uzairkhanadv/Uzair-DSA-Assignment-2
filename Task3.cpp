#include <iostream>
using namespace std;
const int SIZE = 100;
char grid[SIZE][SIZE];
int n;
int countcells(int r, int c)
{
    if (r < 1 || r > n || c < 1 || c > n)
    {
        return 0;
    }
    if (grid[r][c] != 'W')
    {
        return 0;
    }
    grid[r][c] = 'V';
    int count = 1;
    count += countcells(r + 1, c);
    count += countcells(r - 1, c);
    count += countcells(r, c + 1);
    count += countcells(r, c - 1);
    return count;
}
int main()
{
    cout << "Enter Size of Square: ";
    cin >> n;
    cout << "Enter Grid W for White and B for Black :\n";
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cin >> grid[i][j];
        }
    }
    int areas = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (grid[i][j] == 'W')
            {
                areas++;
                int cells = countcells(i, j);
                cout << "Area " << areas << " Size = " << cells << endl;
            }
        }
    }
    cout << "Total White Areas = " << areas << endl;
    return 0;
}