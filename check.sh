#!/bin/bash
run-clang-tidy-18 -p build/release \
            -checks='-*,bugprone-*,modernize-*,performance-*' \
            -header-filter='^(cpp11|cpp20|cpp23|idioms|arch|principles)/.*' \
            -j"$(nproc)" 2>&1 | tee tidy.log
          ! grep -q "warning:" tidy.log || (echo "clang-tidy found warnings" && exit 1)