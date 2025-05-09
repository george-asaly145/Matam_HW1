#include <iostream>
#include "Transaction.h"

using namespace std;

string hash(int key, const string& value1, const string& value2);
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or
// click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    // TIP Press <shortcut actionId="RenameElement"/> when your caret is at the
    // <b>lang</b> variable name to see how CLion can help you rename it.
    auto lang = "C++";
    std::cout << "Hello and welcome to " << lang << "!\n";

    for (int i = 1; i <= 5; i++) {
        // TIP Press <shortcut actionId="Debug"/> to start debugging your code.
        // We have set one <icon src="AllIcons.Debugger.Db_set_breakpoint"/>
        // breakpoint for you, but you can always add more by pressing
        // <shortcut actionId="ToggleLineBreakpoint"/>.
        std::cout << "i = " << i << std::endl;
    }

    return 0;
}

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