#pragma once


class UniqueFd {
    int fd = -1;

public:
    UniqueFd() = default;
    explicit UniqueFd(int fileDescriptor);
    ~UniqueFd();

    UniqueFd(const UniqueFd&) = delete;
    UniqueFd& operator=(const UniqueFd&) = delete;

    UniqueFd(UniqueFd&& other) noexcept;
    UniqueFd& operator=(UniqueFd&& other) noexcept;

    int get() const;
    explicit operator bool() const;
    void reset(int newFd = -1);
};
