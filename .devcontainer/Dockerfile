FROM gcc:13
RUN apt-get update \
 && apt-get install -y --no-install-recommends libgtest-dev clang-format make \
 && rm -rf /var/lib/apt/lists/*