#ifndef BACKTRACKING_H
#define BACKTRACKING_H

#include <string>
#include <vector>
#include "alignmentData.h"

void recursion(
    const AlignmentData &data,
    std::string currStringOne,
    std::string currStringTwo,
    int currIdxSeqOne,
    int currIdxSeqTwo, 
    std::vector<std::vector<std::string>> alignedSequences
);

int printPossibleAlignents(
    const std::vector<std::vector<std::string>>& alignedSequences,
    const AlignmentData& data
);

#endif