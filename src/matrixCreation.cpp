#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<vector<int>> createGlobalSeqMatrix(string seqOne, string seqTwo, int pGap, int pMismatch, int match) {
    int m = seqOne.size();
    int n = seqTwo.size();

    // vector with m + 1 elements each a vector of size n + 1
    vector<vector<int>> matrix(m + 1, vector<int>(n + 1));

    // deal with initial row and column
    int ini = 0;
    for (int i = 0; i < m + 1; i++) {
        matrix[i][0] = ini;
        ini = ini + pGap;
    }

    ini = 0;
    for (int j = 0; j < n + 1; j++) {
        matrix[0][j] = ini;
        ini = ini + pGap;
    }

    //traverse row by row
    for (int i = 1; i < m + 1; i++) {
        for (int j = 1; j < n + 1; j++) {
            char one = seqOne[i - 1];
            char two = seqTwo[j - 1];

            int val1, val2, val3;
            val2 = matrix[i - 1][j] + pGap;
            val3 = matrix[i][j - 1] + pGap;

            if (one == two) {
                val1 = matrix[i - 1][j - 1] + match;
            }
            else {
                val1 = matrix[i - 1][j - 1] + pMismatch;
            }
            
            int correctPlacement = max(val1, max(val2, val3));
            matrix[i][j] = correctPlacement;
        }
    }
    return matrix;
}


enum class AlignmentType {
    GLOBAL,
    LOCAL,
    END_FREE
};

// to store results for local and end free alignment types
struct result {
    AlignmentType alignment_type;
    int highest_score;
    vector<pair<int, int>> highest_scoring_coordinates;
    vector<vector<int>> matrix;
};

// function to create local alignment matrix
result createLocalSeqMatrix(string seqOne, string seqTwo, int pGap, int pMismatch, int match) {
    int m = seqOne.size();
    int n = seqTwo.size();

    result alignment_matrix;
    alignment_matrix.alignment_type = AlignmentType::LOCAL;
    alignment_matrix.highest_score = 0;

    // vector with m + 1 elements each a vector of size n + 1
    vector<vector<int>> matrix(m + 1, vector<int>(n + 1));

    // make initial rows and columns to be 0
    for (int i = 0; i <= m; i++) {
        matrix[i][0] = 0;
    }

    for (int j = 1; j <= n; j++) {
        matrix[0][j] = 0;
    }

    //traverse row by row
    for (int i = 1; i < m + 1; i++) {
        for (int j = 1; j < n + 1; j++) {
            char one = seqOne[i - 1];
            char two = seqTwo[j - 1];

            int val1, val2, val3;
            val2 = matrix[i - 1][j] + pGap;
            val3 = matrix[i][j - 1] + pGap;

            if (one == two) {
                val1 = matrix[i - 1][j - 1] + match;
            }
            else {
                val1 = matrix[i - 1][j - 1] + pMismatch;
            }
            
            int correctPlacement = max(val1, max(val2, val3));

            if (correctPlacement < 0) {
                correctPlacement = 0;
            }

            matrix[i][j] = correctPlacement;

            if (correctPlacement > alignment_matrix.highest_score) {
                pair<int, int> curr_pair = {i, j};
                vector<pair<int, int>> new_vec = {curr_pair};
                
                alignment_matrix.highest_score = correctPlacement;

                alignment_matrix.highest_scoring_coordinates = new_vec;
            }
            else if (correctPlacement == alignment_matrix.highest_score && correctPlacement > 0) {
                pair<int, int> curr_pair = {i, j};
                alignment_matrix.highest_scoring_coordinates.push_back(curr_pair);
            }
        }
    }
    
    alignment_matrix.matrix = matrix;

    return alignment_matrix;
}

// function to create an end free alignment matrix
result createEndFreeSeqMatrix(string seqOne, string seqTwo, int pGap, int pMismatch, int match) {
    int m = seqOne.size();
    int n = seqTwo.size();

    // vector with m + 1 elements each a vector of size n + 1
    vector<vector<int>> matrix(m + 1, vector<int>(n + 1));

    // create output struct 
    result alignmentInfo;
    alignmentInfo.alignment_type = AlignmentType::END_FREE;
    alignmentInfo.highest_score = 0;


    // make initial rows and columns 0
    for (int i = 0; i <= m; i++) {
        matrix[i][0] = 0;
    }

    for (int j = 1; j <= n; j++) {
        matrix[0][j] = 0;
    }

    // traverse each cell and update scores
    // method: row then column traversal
    // start from 2nd row and 2nd column

    for (int i = 1; i < m + 1; i++) {
        for (int j = 1; j < n + 1; j++) {
            char one = seqOne[i - 1];
            char two = seqTwo[j - 1];

            int val1, val2, val3;
            val2 = matrix[i - 1][j] + pGap;
            val3 = matrix[i][j - 1] + pGap;

            if (one == two) {
                val1 = matrix[i - 1][j - 1] + match;
            }
            else {
                val1 = matrix[i - 1][j - 1] + pMismatch;
            }
            
            int correctPlacement = max(val1, max(val2, val3));
            matrix[i][j] = correctPlacement;
        }
    }

    // search for best entries in the last column

    for (int i = 0; i <= m; i++) {
        int curr_score = matrix[i][n];

        if (curr_score > alignmentInfo.highest_score) {
            pair<int, int> curr_pair = {i, n};
            alignmentInfo.highest_score = curr_score;
            alignmentInfo.highest_scoring_coordinates = {curr_pair};
        }
        else if (curr_score == alignmentInfo.highest_score) {
            pair<int, int> curr_pair = {i , n};
            alignmentInfo.highest_scoring_coordinates.push_back(curr_pair);
        }
    }

    // search for best entries in the last row

    for (int i = 0; i < n; i++) {
        int curr_score = matrix[m][i];

        if (curr_score > alignmentInfo.highest_score) {
            pair<int, int> curr_pair = {m, i};
            alignmentInfo.highest_score = curr_score;
            alignmentInfo.highest_scoring_coordinates = {curr_pair};
        }
        else if (curr_score == alignmentInfo.highest_score) {
            pair<int, int> curr_pair = {m, i};
            alignmentInfo.highest_scoring_coordinates.push_back(curr_pair);
        }
    }

    alignmentInfo.matrix = matrix;

    return alignmentInfo;
}

void displaySeqMatrix(string seqOne, string seqTwo, vector<vector<int>> seqMatrix) {
    int m = seqOne.size();
    int n = seqTwo.size();

    cout << endl;

    // Print seqOne along the top
    cout << "\t\t";

    for (int i = 0; i < n; i++) {
        cout << seqTwo[i] << "\t";
    }

    cout << endl;

    // Print matrix
    for (int i = 0; i < m + 1; i++) {

        cout << endl;

        // Print seqTwo character on the left
        if (i == 0) {
            cout << "\t";
        } else {
            cout << seqOne[i - 1] << "\t";
        }

        for (int j = 0; j < n + 1; j++) {
            cout << seqMatrix[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;
}


void takeInput(string& seqOne, string& seqTwo, int& match, int& pMismatch, int& pGap) {
    cout << "First Sequence: ";
    cin >> seqOne;

    cout << "Second Sequence: ";
    cin >> seqTwo;

    cout << "Enter match bonus: ";
    cin >> match;

    cout << "Enter mismatch penalty: ";
    cin >> pMismatch;

    cout << "Enter gap penalty: ";
    cin >> pGap;
}
