#ifndef ADD_COMMAND_H
#define ADD_COMMAND_H

//view object type -> "git cat-file -t <full-hash>"
//view object content -> "git cat-file -p <full-hash>"
//view all object hashes and their type -> "git cat-file --batch-all-objects --batch-check='%(objectname) %(objecttype)'""
//find commit and tree objects -> git cat-file --batch-check --batch-all-objects | grep -E "tree|commit"

// enum class TreeItemObjectType {
//     blob = 0,
//     tree = 1
// };
//
// enum class FileMode {
//     blob = 100644,
//     tree = 40000,
//     executable = 100755
// };

/** Reads commandline arguments to place files into staging
 *  Detects deleted files and folder to place changes in staging
 */
void runAddCommand(const int &argumentsLength, char *commandLineArguments[]);

bool areArgumentsValid(const int &argumentsLength, char *commandLineArguments[]);

std::string returnInvalidArgument(const int& argumentsLength, char* commandLineArguments[]);


/** Parts of the index file
*       1. Entry Count: 32-bit 4-byte number of index entries, how many files or entries are in the index
*       2. File Mode: 32-bits, 4-byte
*       3. SHA-256 Hash: 256 bits, 32 bytes which are treated differently while reading
*       4. Path Length: 16 bits, 2 bytes
*       5. File Path: N amount of bytes to be turned into strings
*/
void writeIndexFile(uint32_t entryCount);

#endif
