#include <iostream>
#include "BlockChain.h"
#include "Transaction.h"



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
  Transaction newTransaction = {value,sender,receiver};
  BlockChain* newBlock = new BlockChain{blockChain.nextBlock,newTransaction,timestamp};

  blockChain.nextBlock = newBlock;

  }

void BlockChainAppendTransaction(
        BlockChain& blockChain,
        const Transaction& transaction,
        const string& timestamp
) {
  BlockChain* newBlock = new BlockChain{blockChain.nextBlock,transaction,timestamp};

  blockChain.nextBlock = newBlock;
  }


BlockChain BlockChainLoad(ifstream& file) {
while(!file.eof()) {
  
}

}