FROM debian:bookworm-slim AS build
RUN apt-get update \
    && apt-get install -y --no-install-recommends cmake g++ make \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY CMakeLists.txt main.cpp parity_order.cpp parity_order.hpp ./
RUN cmake -S . -B /build -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXE_LINKER_FLAGS=-static \
    && cmake --build /build

FROM scratch
WORKDIR /lab
COPY --from=build /build/lab32 /lab/lab32
COPY input_one_array.txt /lab/input_one_array.txt
ENTRYPOINT ["/lab/lab32"]
