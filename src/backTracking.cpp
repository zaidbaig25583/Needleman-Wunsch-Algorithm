#include "matrixCreation.h"
#include "alignmentData.h"
#include <iostream>


using namespace std;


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


void align_global(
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

        align_global(data, newStringOne, newStringTwo, 
            currIdxSeqOne - 1, currIdxSeqTwo, 
            alignedSequences);
    }
    
    if (currScore == remLeft) {
        string newStringOne =  '-' + currStringOne;
        string newStringTwo = data.seqTwo[currIdxSeqTwo - 1] + currStringTwo;

        align_global(data, newStringOne, newStringTwo, 
            currIdxSeqOne, currIdxSeqTwo - 1, 
            alignedSequences);
    }
    
    if (currScore == remDiag) {
        string newStringOne =  data.seqOne[currIdxSeqOne - 1] + currStringOne;
        string newStringTwo = data.seqTwo[currIdxSeqTwo - 1] + currStringTwo;

        align_global(data, newStringOne, newStringTwo, 
            currIdxSeqOne - 1, currIdxSeqTwo - 1, 
            alignedSequences);
    }
}

// call this from main
vector<vector<string>> global_alignment_caller(const string &seqOne, const string &seqTwo, int pGap, int pMismatch, int match, int display_matrix) {
    int m = seqOne.size();
    int n = seqTwo.size();

    AlignmentData data = {seqOne, seqTwo, match, pGap, pMismatch};

    data.seqMatrix = createGlobalSeqMatrix(seqOne, seqTwo, pGap, pMismatch, match);

    if (display_matrix) {
        displaySeqMatrix(seqOne, seqTwo, data.seqMatrix);
    }
    
    string currStringOne;
    string currStringTwo;
    vector<vector<string>> alignments;
    align_global(data, currStringOne, currStringTwo, m, n, alignments);

    int final_score = printPossibleAlignments(alignments, data);

    cout << "Global alignment score: " << final_score << endl;

    return alignments;
}

void align_local(
            const AlignmentData &data,
            string currStringOne,
            string currStringTwo,
            int currIdxSeqOne,
            int currIdxSeqTwo,
            vector<vector<string>>& alignedSequences) 
{   
    if (data.seqMatrix[currIdxSeqOne][currIdxSeqTwo] == 0) {
        vector<string> new_alignment = {currStringOne, currStringTwo};
        alignedSequences.push_back(new_alignment);
        return;
    }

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

        align_local(data, newStringOne, newStringTwo, 
            currIdxSeqOne - 1, currIdxSeqTwo, 
            alignedSequences);
    }
    
    if (currScore == remLeft) {
        string newStringOne =  '-' + currStringOne;
        string newStringTwo = data.seqTwo[currIdxSeqTwo - 1] + currStringTwo;

        align_local(data, newStringOne, newStringTwo, 
            currIdxSeqOne, currIdxSeqTwo - 1, 
            alignedSequences);
    }
    
    if (currScore == remDiag) {
        string newStringOne =  data.seqOne[currIdxSeqOne - 1] + currStringOne;
        string newStringTwo = data.seqTwo[currIdxSeqTwo - 1] + currStringTwo;

        align_local(data, newStringOne, newStringTwo, 
            currIdxSeqOne - 1, currIdxSeqTwo - 1, 
            alignedSequences);
    }
}

// call this from main
vector<vector<string>> local_alignment_caller(const string &seqOne, const string &seqTwo, int pGap, int pMismatch, int match, int display_matrix) {
    // first create alignment matrices
    result AlignmentResult = createLocalSeqMatrix(seqOne, seqTwo, pGap, pMismatch, match);

    // if we want to display

    if (display_matrix) {
        displaySeqMatrix(seqOne, seqTwo, AlignmentResult.matrix);
    }

    AlignmentData data = {seqOne, seqTwo, match, pGap, pMismatch};
    
    vector<pair<int, int>> possible_coord = AlignmentResult.highest_scoring_coordinates;
    vector<vector<string>> alignments;

    // now find alignments from the matrix
    for (pair<int, int> curr_pair : possible_coord) {
        string currStringOne;
        string currStringTwo;
        align_local(data, currStringOne, currStringTwo, curr_pair.first, curr_pair.second, alignments);
    }

    // print the found alignments and print score
    int final_score = printPossibleAlignments(alignments, data);
    cout << "Local Alignment score: " << final_score << endl;

    return alignments;
}

void align_end_free(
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

        align_end_free(data, newStringOne, newStringTwo, 
            currIdxSeqOne - 1, currIdxSeqTwo, 
            alignedSequences);
    }
    
    if (currScore == remLeft) {
        string newStringOne =  '-' + currStringOne;
        string newStringTwo = data.seqTwo[currIdxSeqTwo - 1] + currStringTwo;

        align_end_free(data, newStringOne, newStringTwo, 
            currIdxSeqOne, currIdxSeqTwo - 1, 
            alignedSequences);
    }
    
    if (currScore == remDiag) {
        string newStringOne =  data.seqOne[currIdxSeqOne - 1] + currStringOne;
        string newStringTwo = data.seqTwo[currIdxSeqTwo - 1] + currStringTwo;

        align_end_free(data, newStringOne, newStringTwo, 
            currIdxSeqOne - 1, currIdxSeqTwo - 1, 
            alignedSequences);
    }
}

vector<string> alignment_completer(vector<vector<string>> &alignedSequences, int startIdxSeqOne, int startIdxSeqTwo, const string &seqOne, const string &seqTwo) {
    int m = seqOne.size();
    int n = seqTwo.size();

    if (startIdxSeqOne != m) {
        for (vector<string> &curr_alignment : alignedSequences) {
            for (int idx = startIdxSeqOne; idx < m; idx++) {
                curr_alignment[0] += seqOne[idx];
                curr_alignment[1] += '-';
            }
        }
    }

    else if (startIdxSeqTwo != n) {
        for (vector<string> &curr_alignment : alignedSequences) {
            for (int idx = startIdxSeqTwo; idx < n; idx++) {
                curr_alignment[0] += '-';
                curr_alignment[1] += seqTwo[idx];
            }
        }
    }

    // find contiguous possible sequences
    
    vector<string> contiguous_sequences;

    for (vector<string> &curr_alignment : alignedSequences) {
        int length = curr_alignment[0].size();
        string curr_contig;
        for (int i = 0; i < length; i++) {
            if (curr_alignment[0][i] == curr_alignment[1][i]) {
                curr_contig += curr_alignment[0][i];
            }
            else {
                curr_contig = curr_contig + '[' + curr_alignment[0][i] + '/' + curr_alignment[1][i] + ']';
            }
        }

        contiguous_sequences.push_back(curr_contig);
    }
    
    return contiguous_sequences;
}

// call this from main
vector<vector<string>> end_free_alignment_caller (
    const string &seqOne,
    const string &seqTwo,
    int pGap,
    int pMismatch,
    int match,
    int display_matrix) 
{
    // First create the alignment matrix
    result AlignmentResult =
        createEndFreeSeqMatrix(seqOne, seqTwo, pGap, pMismatch, match);

    if (display_matrix) {
        displaySeqMatrix(seqOne, seqTwo, AlignmentResult.matrix);
    }

    AlignmentData data = {seqOne, seqTwo, match, pGap, pMismatch};

    vector<pair<int, int>> possible_coord =
        AlignmentResult.highest_scoring_coordinates;

    vector<vector<string>> alignments;
    vector<string> contiguous_alignments;

    // Find alignments from each optimal endpoint
    for (pair<int, int> curr_pair : possible_coord) {

        // Remember where this endpoint's alignments will begin
        int start = alignments.size();

        string currStringOne;
        string currStringTwo;

        align_end_free(data, currStringOne, currStringTwo, curr_pair.first, curr_pair.second, alignments);

        // Extract only the alignments generated from this endpoint
        vector<vector<string>> current_alignments(alignments.begin() + start, alignments.end());

        // Complete the free trailing ends for this endpoint
        vector<string> current_contiguous = alignment_completer(
            current_alignments,
            curr_pair.first,
            curr_pair.second,
            seqOne,
            seqTwo
        );

        // Store the completed contiguous representations
        contiguous_alignments.insert(
            contiguous_alignments.end(),
            current_contiguous.begin(),
            current_contiguous.end()
        );
    }

    // Print the completed alignments in contiguous notation
    for (const string& alignment : contiguous_alignments) {
        cout << alignment << endl;
    }

    return alignments;
}
