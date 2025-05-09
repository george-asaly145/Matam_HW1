#include <iostream>
#include "BlockChain.h"

int main() {

    auto lang = "C++";
    std::cout << "Hello and welcome to " << lang << "!\n";

    for (int i = 1; i <= 5; i++) {

        std::cout << "i = " << i << std::endl;
    }

    return 0;
}

int BlockChainGetSize(const BlockChain& blockChain){
    int counter = 0;
    const BlockChain* pCurBlock = &blockChain;
    while(pCurBlock != nullptr){
      counter++;
      pCurBlock = pCurBlock->nextBlock;
    }
  return counter;
}
