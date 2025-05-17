#include <fstream>
#include "Utilities.h"
#include "BlockChain.h"
#include <iostream>

int main(int argc,char** argv) {
    if (argc != 4) {
        std::cout << getErrorMessage() << std::endl;
        return 1;
    }

    std::string operation = argv[1];
    if (operation != "format" && operation != "hash" &&
        operation != "verify" && operation != "compress") {
        std::cout << getErrorMessage() << std::endl;
        return 1;
        }

    std::ifstream sourceFile(argv[2]);
    std::ofstream targetFile(argv[3]);
    BlockChain head = BlockChainLoad(sourceFile);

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
        std::ifstream targetToVerifyFile(argv[3]);

        if (BlockChainVerifyFile(head,targetToVerifyFile)) {
            std::cout << "Verification passed" << std::endl;
        } else {
            std::cout << "Verification failed" << std::endl;
        }
    }
    deleteBlockChain(head);
    return 0;
}