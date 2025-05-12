#include <fstream>
#include "Utilities.h"
#include "BlockChain.h"
#include <iostream>;

int main(int argc,char** argv) {
    if (argc != 3) {
    getErrorMessage();
    return 0;
    }

    string operation = argv[0];
    std::ifstream sourceFile(argv[1]);
    std::ofstream targetFile(argv[2]);
    BlockChain head = BlockChainLoad(sourceFile);
;
    if (operation == "format") {
        BlockChainDump(head,targetFile);
    }
    if (operation == "hash") {
        BlockChainDumpHashed(head,targetFile);
    }
    if (operation == "compress") {
        BlockChainCompress(head);
        BlockChainDump(head,targetFile);
    }
    if (operation == "verify") {
       if (BlockChainVerifyFile(head,sourceFile)) {
           std::cout << "Verification passed";
       } else {
           std::cout << "Verification failed";
       }
    }
    deleteBlockChain(head);
    return 0;
}