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

int BlockChainPersonalBalance(const BlockChain& blockChain, const string& name){
  int numOfSendedCoins = 0,numOfReceivedCoins = 0;
  const BlockChain* pCurBlock = &blockChain;
  while(pCurBlock != nullptr) {

    if(pCurBlock->transaction.sender == name) {
      numOfSendedCoins += pCurBlock->transaction.value;
    }

    if(pCurBlock->transaction.receiver == name) {
      numOfReceivedCoins += pCurBlock->transaction.value;
    }

    pCurBlock = pCurBlock->nextBlock;
  }
  return numOfReceivedCoins - numOfSendedCoins;
}

void BlockChainAppendTransaction(
        BlockChain& blockChain,
        unsigned int value,
        const string& sender,
        const string& receiver,
        const string& timestamp
) {

  }

void BlockChainAppendTransaction(
        BlockChain& blockChain,
        const Transaction& transaction,
        const string& timestamp
) {

  }