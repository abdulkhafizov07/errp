FROM alpine:latest AS builder

RUN apk add build-base

WORKDIR /app
COPY main.c .

RUN gcc main.c -o main -static

FROM alpine:latest

WORKDIR /app

COPY --from=builder /app/main .

EXPOSE 8080

CMD ["./main"]
