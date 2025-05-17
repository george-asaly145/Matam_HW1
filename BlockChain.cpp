#include "BlockChain.h"
#include "Transaction.h"
using namespace std;
int BlockChainGetSize(const BlockChain& blockChain){
    int counter = 0;
    const BlockChain* pCurBlock = &blockChain;
    while(pCurBlock->nextBlock != nullptr){
      counter++;
      pCurBlock = pCurBlock->nextBlock;
    }
  return counter;
}

int BlockChainPersonalBalance(const BlockChain& blockChain, const string& name){
  int numOfSendedCoins = 0,numOfReceivedCoins = 0;
  const BlockChain* pCurBlock = &blockChain;
  while(pCurBlock->nextBlock != nullptr) {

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
  BlockChain* oldBlock = new BlockChain{blockChain.nextBlock,
    blockChain.transaction, blockChain.timeOfTransaction};

  blockChain.transaction = transaction;
  blockChain.timeOfTransaction = timestamp;
  blockChain.nextBlock = oldBlock;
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
    return BlockChain{nullptr,
      Transaction{0,"" ,"" }, ""};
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
  while(currBlock->nextBlock != nullptr) {
    file << index << "." << endl;
    TransactionDumpInfo(currBlock->transaction,file);

    file << "Transaction timestamp: " << currBlock->timeOfTransaction << endl;
    currBlock = currBlock->nextBlock;
    index++;
  }
}

bool BlockChainVerifyFile(const BlockChain& blockChain, std::ifstream& file) {
  const BlockChain* currBlock = &blockChain;
  string line;
  int size = BlockChainGetSize(blockChain);

  while (file >> line) {
    if (size < 0) return false;
    if (TransactionVerifyHashedMessage(currBlock->transaction, line) == false) {
        return false;
    }
    currBlock = currBlock->nextBlock;
    size--;
  }

  return (size == 0);
}

void BlockChainDumpHashed(const BlockChain& blockChain, ofstream& file) {
  const BlockChain* currBlock = &blockChain;

  while(currBlock->nextBlock != nullptr) {
    if (currBlock->nextBlock->nextBlock != nullptr) {
      file << TransactionHashedMessage(currBlock->transaction) << endl;
    } else {
      file << TransactionHashedMessage(currBlock->transaction);
    }
    currBlock = currBlock->nextBlock;
  }
}

void BlockChainCompress(BlockChain& blockChain) {

  BlockChain* currBlock = &blockChain;

  string curSender,nextSender,curReceiver,nextReceiver;
  while(currBlock->nextBlock != nullptr) {

    curSender = currBlock->transaction.sender;
    curReceiver = currBlock->transaction.receiver;

    nextSender = currBlock->nextBlock->transaction.sender;
    nextReceiver = currBlock->nextBlock->transaction.receiver;

    if (curSender == nextSender && curReceiver == nextReceiver) {

      currBlock->transaction.value += currBlock->nextBlock->transaction.value;

      BlockChain* toDelete = currBlock->nextBlock;
      currBlock->nextBlock = toDelete->nextBlock;
      delete toDelete;
    }
    else {
      currBlock = currBlock->nextBlock;
    }
  }
}
void BlockChainTransform(BlockChain& blockChain, updateFunction function) {
  BlockChain* currBlock = &blockChain;
  while(currBlock->nextBlock != nullptr) {
    function(currBlock->transaction.value);
    currBlock = currBlock->nextBlock;
  }
}

void deleteBlockChain(BlockChain& blockChain) {
  while(blockChain.nextBlock != nullptr) {
    BlockChain* toDelete = blockChain.nextBlock;
    blockChain.nextBlock = blockChain.nextBlock->nextBlock;
    delete toDelete;
  }
}