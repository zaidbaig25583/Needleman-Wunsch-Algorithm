#ifndef ALIGNMENTDATA_H
#define ALIGNMENTDATA_H

#include <string>
#include <vector>

struct AlignmentData {
    std::string seqOne;
    std::string seqTwo;
    
    int match;
    int pGap;
    int pMismatch;

    std::vector<std::vector<int>> seqMatrix;
};

#endif