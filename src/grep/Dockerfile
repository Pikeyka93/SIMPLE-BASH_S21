FROM ubuntu:latest

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    make \
    gcc \
    g++ \
    coreutils \
    diffutils \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /work
COPY . .

CMD ["bash", "-lc", "\
echo '=== BUILD ===' && \
make clean && \
make main && \
echo && \
echo '=== TEST: short flags ===' && \
./s21_cat -nsbETv file.txt > yours.txt && \
cat -nsbETv file.txt > sys.txt && \
diff -u sys.txt yours.txt && \
echo 'OK: short flags' && \
echo && \
echo '=== TEST: long flags ===' && \
./s21_cat --number --squeeze-blank file.txt > yours.txt && \
cat --number --squeeze-blank file.txt > sys.txt && \
diff -u sys.txt yours.txt && \
echo 'OK: long flags' && \
echo && \
echo 'ALL TESTS PASSED !!!!!!' && \
bash"]
