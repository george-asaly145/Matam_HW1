
#include <iostream>
#include "BlockChain.h"
#include "Transaction.h"
using namespace std;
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
        const Transaction& transaction,
        const string& timestamp
) {

  BlockChain* newBlock = new BlockChain{&blockChain,transaction,timestamp};
  blockChain = *newBlock;
}

void BlockChainAppendTransaction(
        BlockChain& blockChain,
        unsigned int value,
        const string& sender,
        const string& receiver,
        const string& timestamp
) {
  Transaction newTransaction =  Transaction{value,sender,receiver};

  BlockChainAppendTransaction(blockChain,newTransaction,timestamp);

  }


BlockChain BlockChainLoad(ifstream& file) {
    if (file.eof()) {
        BlockChain* chain = nullptr;
        return *chain;
    }

    Transaction currT;
      string timeStamp;
		file >> currT.sender >> currT.receiver >> currT.value >> timeStamp;

    BlockChain headOfChain = BlockChainLoad(file);
        BlockChainAppendTransaction(headOfChain,currT,timeStamp);
    return headOfChain;
}
void BlockChainDump(const BlockChain& blockChain, ofstream& file) {
  const BlockChain* currBlock = &blockChain;
  int index = 1;
  file << "BlockChain Info:" << endl;
  while(currBlock != nullptr) {
    file << index + "." << endl;
      TransactionDumpInfo(currBlock->transaction,file);
    file << "Transaction Timestamp: " + currBlock->timeOfTransaction << endl;
    currBlock = currBlock->nextBlock;
    index++;
  }
}

bool BlockChainVerifyFile(const BlockChain& blockChain, std::ifstream& file) {
    string line;
  const BlockChain* currBlock = &blockChain;

  while(!file.eof) {
    getline(file,line);
    if(!TransactionVerifyHashedMessage(currBlock->transaction,line)) {
      return false;
    }
    currBlock = currBlock->nextBlock;
  }
  return true;
}



