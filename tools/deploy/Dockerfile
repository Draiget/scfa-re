# Build from tools/:  docker build -f deploy/Dockerfile -t <registry>/mpemu-server:<tag> .
FROM golang:1.25.5-alpine@sha256:ac09a5f469f307e5da71e766b0bd59c9c49ea460a528cc3e6686513d64a6f1fb AS build
WORKDIR /src
COPY go.mod go.sum ./
RUN go mod download
COPY . .
RUN CGO_ENABLED=0 go build -trimpath -ldflags '-s -w' -o /out/mpemu-server ./cmd/mpemu-server

FROM gcr.io/distroless/static-debian12:nonroot@sha256:afa5c872c891853ca7fcf1f12c3edb23f7eeef36189728842dd51042ff57f7ab
COPY --from=build /out/mpemu-server /mpemu-server
# MPEMU_SECRET comes from the orchestrator (Vault / secrets-store CSI), never the image.
ENTRYPOINT ["/mpemu-server", "-http", "0.0.0.0:8080", "-logs", "/tmp/mpemu-logs"]
