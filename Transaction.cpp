#include "Transaction.h"
#include "Utilities.h"

using namespace std;


void TransactionDumpInfo(const Transaction& transaction, ofstream& file) {

    file << "Sender Name: " << transaction.sender << endl;
    file << "Receiver Name: " << transaction.receiver << endl;
    file << "Transaction Value: " << transaction.value << endl;
}

string TransactionHashedMessage(const Transaction& transaction) {

    return ::hash((int)transaction.value,transaction.sender,transaction.receiver);
}

bool TransactionVerifyHashedMessage(const Transaction& transaction,string hashedMessage) {


    string hashedMessageToCheck = ::hash((int)transaction.value,
        transaction.sender,transaction.receiver);
    if (hashedMessageToCheck == hashedMessage)
        return true; // the given hashed message is suitable to this transaction
    return false;// the given hashed message is not suitable to this transaction
}


