#include "Transaction.h"

using namespace std;

string hash(int key, const string& value1, const string& value2);


void TransactionDumpInfo(const Transaction& transaction, ofstream& file) {
    unsigned int value = transaction.value;
    string sender = transaction.sender;
    string receiver = transaction.receiver;

    file << "Sender Name: " + sender << endl;
    file << "Receiver Name: " + receiver << endl;
    file << "Transaction Value: " + value << endl;
}

string TransactionHashedMessage(const Transaction& transaction) {
    unsigned int value = transaction.value;
    string sender = transaction.sender;
    string receiver = transaction.receiver;

    return ::hash((int)value,sender,receiver);
}

bool TransactionVerifyHashedMessage(const Transaction& transaction,string hashedMessage) {
    unsigned int value = transaction.value;
    string sender = transaction.sender;
    string receiver = transaction.receiver;

    string hashedMessageToCheck = ::hash((int)value,sender,receiver);
    if (hashedMessageToCheck == hashedMessage)
        return true; // the given hashed message is suitable to this transaction
    return false;// the given hashed message is not suitable to this transaction
}