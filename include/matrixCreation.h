#ifndef MATRIXCREATION_H
#define MATRIXCREATION_H

#include <vector>
#include <string>

// structs

enum class AlignmentType {
    GLOBAL,
    LOCAL,
    END_FREE
};

struct result {
    AlignmentType alignment_type;
    int highest_score;
    std::vector<std::pair<int, int>> highest_scoring_coordinates;
    std::vector<std::vector<int>> matrix;
};


// functions

std::vector<std::vector<int>> createSeqMatrix(
    std::string seqOne,
    std::string seqTwo,
    int pGap,
    int pMismatch,
    int match
);

void displaySeqMatrix(
    std::string seqOne,
    std::string seqTwo,
    std::vector<std::vector<int>> seqMatrix
);

void takeInput(
    std::string& seqOne,
    std::string& seqTwo,
    int& match,
    int& pMismatch,
    int& pGap
);

#endif
