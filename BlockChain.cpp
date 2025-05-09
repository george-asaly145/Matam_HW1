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
    int counter = 1;
    BlockChain* curBlock = blockChain.nextBlock;
    while(curBlock != nullptr){
      counter++;
      curBlock = curBlock->nextBlock;
    }
  return counter;
}