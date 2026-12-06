# The network lab's image (tools/netcompare/lab.py): the Linux build image (tools/linux/Dockerfile, tagged
# faf-linux:22.04), so the binaries built there run here, plus what the lab needs to make networks: iproute2 (ip, tc
# with netem and tbf), iptables and conntrack for the home routers' address translation, coturn for STUN and TURN, and
# iperf3 for a second device's traffic on a player's line. Run it with --privileged.
#
#   docker build -t faf-netlab:22.04 tools/netcompare
FROM faf-linux:22.04
USER root
RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
      iproute2 iptables conntrack coturn iperf3 \
 && rm -rf /var/lib/apt/lists/*
