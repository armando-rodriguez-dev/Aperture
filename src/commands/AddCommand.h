#ifndef ADD_COMMAND_H
#define ADD_COMMAND_H

//view object type -> "git cat-file -t <full-hash>"
//view object content -> "git cat-file -p <full-hash>"
//view all object hashes and their type -> "git cat-file --batch-all-objects --batch-check='%(objectname) %(objecttype)'""

enum class TreeItemObjectType {
    blob = 0,
    tree = 1
};

enum class FileMode {
    blob = 100644,
    tree = 40000,
    executable = 100755
};



#endif
