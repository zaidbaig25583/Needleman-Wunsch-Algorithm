#ifndef BACKTRACKING_H
#define BACKTRACKING_H

#include <string>
#include <vector>
#include "alignmentData.h"

int printPossibleAlignments(
    const std::vector<std::vector<std::string>>& alignedSequences,
    const AlignmentData& data
);


// global alignment algorithms

void align_global(
    const AlignmentData &data,
    std::string currStringOne,
    std::string currStringTwo,
    int currIdxSeqOne,
    int currIdxSeqTwo,
    std::vector<std::vector<std::string>>& alignedSequences
);

std::vector<std::vector<std::string>> global_alignment_caller(
    const std::string &seqOne,
    const std::string &seqTwo,
    int pGap,
    int pMismatch,
    int match,
    int display_matrix
);


// local alignment algorithms

void align_local(
    const AlignmentData &data,
    std::string currStringOne,
    std::string currStringTwo,
    int currIdxSeqOne,
    int currIdxSeqTwo,
    std::vector<std::vector<std::string>>& alignedSequences
);

std::vector<std::vector<std::string>> local_alignment_caller(
    const std::string &seqOne,
    const std::string &seqTwo,
    int pGap,
    int pMismatch,
    int match,
    int display_matrix
);


// end free alignment algorithms

void align_end_free(
    const AlignmentData &data,
    std::string currStringOne,
    std::string currStringTwo,
    int currIdxSeqOne,
    int currIdxSeqTwo,
    std::vector<std::vector<std::string>>& alignedSequences
);

std::vector<std::string> alignment_completer(
    std::vector<std::vector<std::string>> &alignedSequences,
    int startIdxSeqOne,
    int startIdxSeqTwo,
    const std::string &seqOne,
    const std::string &seqTwo
);

std::vector<std::vector<std::string>> end_free_alignment_caller(
    const std::string &seqOne,
    const std::string &seqTwo,
    int pGap,
    int pMismatch,
    int match,
    int display_matrix
);

#endif