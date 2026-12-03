#ifndef COMMON_H
#define COMMON_H

/* Magic string */
#define MAGIC_STRING "#*"

/* Color codes */

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"


/* Status */

typedef enum
{
    failure,
    success

} Status;


/* Operation type */

typedef enum
{
    unsupported,
    encode,
    decode

} Opr_type;

#endif