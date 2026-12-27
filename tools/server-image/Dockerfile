# The dedicated server's image: one game per container, not root, with nothing but the program.
# The build context is the folder holding a built `server` (cmake --preset linux-clang-x64-release).
# Game data is mounted read-only and the output folder writable; docs/reference/SWITCHES.md has the command.
FROM ubuntu:24.04@sha256:541f4bc68ba6724c7bbf055e3f8e9fd1be134f690a5521a22e7904249ed82f09
RUN useradd --uid 10001 --no-create-home --shell /usr/sbin/nologin faf
COPY server /opt/faf/server
USER 10001
WORKDIR /opt/faf
ENTRYPOINT ["/opt/faf/server"]
