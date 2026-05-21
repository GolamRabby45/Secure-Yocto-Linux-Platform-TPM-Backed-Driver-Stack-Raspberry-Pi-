FROM ubuntu:22.04

ARG DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    gawk wget git diffstat unzip texinfo gcc build-essential chrpath socat cpio \
    python3 python3-pip python3-pexpect xz-utils debianutils iputils-ping \
    python3-git python3-jinja2 libegl1-mesa libsdl1.2-dev xterm rsync file \
    locales sudo bc bison flex libssl-dev libncurses5-dev libncursesw5-dev zstd lz4 \
    cmake ninja-build pkg-config && \
    rm -rf /var/lib/apt/lists/*

RUN locale-gen en_US.UTF-8
ENV LANG=en_US.UTF-8
ENV LC_ALL=en_US.UTF-8

RUN pip3 install --no-cache-dir kas

COPY docker/entrypoint.sh /usr/local/bin/secureedge-entrypoint.sh
RUN chmod +x /usr/local/bin/secureedge-entrypoint.sh

WORKDIR /workspace
ENTRYPOINT ["/usr/local/bin/secureedge-entrypoint.sh"]
CMD ["/bin/bash"]
