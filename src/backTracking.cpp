#include "matrixCreation.h"
#include "alignmentData.h"
#include <iostream>


using namespace std;

// this function backtracks in the seqMatrix and is the heart of the alignment problem
// finds all possible alignments of seqOne and seqTwo
// takes in scores match, pMismatch and pGap
// builds up strings into currString vars
// updates currIdx vars
// stores possible solutions in aligned sequences vector
// returns 

// NOTE: this solution is only for global alignment as of now
// would make it compatible with end free and local in later stages of dev

// currIdxSeqOne and currIdxSeqTwo vars move one position ahead for matrix
// as compared to the seqOne and seqTwo strings
// thus use currIdx - 1 for strings
// current limitation: time can become exponential if many alignments exist

void recursion(
            const AlignmentData &data,
            string currStringOne,
            string currStringTwo,
            int currIdxSeqOne,
            int currIdxSeqTwo,
            vector<vector<string>>& alignedSequences) 
{   
    if (currIdxSeqOne == 0 && currIdxSeqTwo == 0) {
        vector<string> possibleSol = {currStringOne, currStringTwo};
        alignedSequences.push_back(possibleSol);
        return;
    }
    else if (currIdxSeqOne == 0) {
        for (int idx = currIdxSeqTwo - 1; idx >= 0; idx--) {
            currStringTwo = data.seqTwo[idx] + currStringTwo;
            currStringOne = '-' + currStringOne;
        }

        vector<string> possibleSol = {currStringOne, currStringTwo};
        alignedSequences.push_back(possibleSol);
        return;
    }
    else if (currIdxSeqTwo == 0) {
        for (int idx = currIdxSeqOne - 1; idx >= 0; idx--) {
            currStringOne = data.seqOne[idx] + currStringOne;
            currStringTwo = '-' + currStringTwo;
        }

        vector<string> possibleSol = {currStringOne, currStringTwo};
        alignedSequences.push_back(possibleSol);
        return;
    }

    // find score of current cell
    int currScore = data.seqMatrix[currIdxSeqOne][currIdxSeqTwo];

    // find scores of adjacent cells
    int scoreUp = data.seqMatrix[currIdxSeqOne - 1][currIdxSeqTwo];
    int scoreLeft = data.seqMatrix[currIdxSeqOne][currIdxSeqTwo - 1];
    int scoreDiag = data.seqMatrix[currIdxSeqOne - 1][currIdxSeqTwo - 1];

    // find scores if we came from the resp. adjacent cells
    int remUp = scoreUp + data.pGap;
    int remLeft = scoreLeft + data.pGap;
    
    // two cases for diagonal scores
    int remDiag = scoreDiag;
    if (data.seqOne[currIdxSeqOne - 1] == data.seqTwo[currIdxSeqTwo - 1]) {
        remDiag += data.match;
    }
    else {
        remDiag += data.pMismatch;
    }

    // compare with current scores
    if (currScore == remUp) {
        string newStringOne = data.seqOne[currIdxSeqOne - 1] + currStringOne;
        string newStringTwo = '-' + currStringTwo;

        recursion(data, newStringOne, newStringTwo, 
            currIdxSeqOne - 1, currIdxSeqTwo, 
            alignedSequences);
    }
    
    if (currScore == remLeft) {
        string newStringOne =  '-' + currStringOne;
        string newStringTwo = data.seqTwo[currIdxSeqTwo - 1] + currStringTwo;

        recursion(data, newStringOne, newStringTwo, 
            currIdxSeqOne, currIdxSeqTwo - 1, 
            alignedSequences);
    }
    
    if (currScore == remDiag) {
        string newStringOne =  data.seqOne[currIdxSeqOne - 1] + currStringOne;
        string newStringTwo = data.seqTwo[currIdxSeqTwo - 1] + currStringTwo;

        recursion(data, newStringOne, newStringTwo, 
            currIdxSeqOne - 1, currIdxSeqTwo - 1, 
            alignedSequences);
    }
}

// returns score
int printPossibleAlignments(const vector<vector<string>> &alignedSequences, const AlignmentData &data) {
    int count = 1;
    int score = 0;

    for (const vector<string> &alignment : alignedSequences) {

        if (alignment.size() != 2 || alignment[0].size() != alignment[1].size()) {
            cout << "Invalid alignment!" << endl;
            continue;
        }

        cout << "Alignment " << count << ":" << endl;

        int currScore = 0;
        // find out middle string
        string middleString;

        for (int idx = 0; idx < alignment[0].size(); idx++) {
            if ((alignment[0][idx] == alignment[1][idx]) && alignment[0][idx] != '-') {
                // match case
                middleString += '|';
                currScore += data.match;
            }
            else {
                // any other case
                middleString += ' ';

                if (alignment[0][idx] == '-' || alignment[1][idx] == '-') {
                    currScore += data.pGap;
                }
                else {
                    currScore += data.pMismatch;
                }
            }
        }

        // check for first run
        if (count == 1) {
            score = currScore;
        }
        else if (score != currScore) {
            cout << "Scores not matching, error!" << endl;
        }

        cout << alignment[0] << endl;
        cout << middleString << endl;
        cout << alignment[1] << endl;

        cout << endl;
        count++;
    }

    return score;
}

int main() {
    string seqOne, seqTwo;
    int pGap, pMismatch, match;

    takeInput(seqOne, seqTwo, match, pMismatch, pGap);

    //initialize matrix
    int m = seqOne.size();
    int n = seqTwo.size();

    vector<vector<int>> seqMatrix = createSeqMatrix(seqOne, seqTwo, pGap, pMismatch, match);

    displaySeqMatrix(seqOne, seqTwo, seqMatrix);

    // create a struct for passing arguments to recursion function
    AlignmentData data = {seqOne, seqTwo, match, pGap, pMismatch, seqMatrix};

    // ready up vars for recursion arguments
    string currStringOne;
    string currStringTwo;
    int currIdxSeqOne = m;
    int currIdxSeqTwo = n;
    vector<vector<string>> alignedSequences;

    // finally, find all possible alignments
    // store them in alignedSequences
    recursion(data, currStringOne, currStringTwo, currIdxSeqOne, currIdxSeqTwo, alignedSequences);

    // read alignedSequences to print all alignments and to find scores
    int score = printPossibleAlignments(alignedSequences, data);

    cout << "Alignment score: " << score << endl;

    return 0;
}
