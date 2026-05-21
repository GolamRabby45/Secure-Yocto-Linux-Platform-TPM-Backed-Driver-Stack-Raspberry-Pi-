# Code Review Checklist

- Driver IOCTL ABI versioning and backward compatibility checked
- All copy_to_user/copy_from_user paths validated
- Transfer length and buffer bounds enforced
- Mutex coverage verified for shared driver state
- Error codes map to recoverable user-space actions
- Userspace tool has usage/help and argument validation
- Unit tests cover parsing and malformed input
- CI pipeline passes on clean checkout
