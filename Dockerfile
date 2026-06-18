FROM ubuntu:latest

ARG DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get upgrade -y

# AJOUT de libx11-dev et build-essential (indispensable pour gcc/make proprement)
RUN apt-get -y install apt-utils git vim \
    build-essential gcc make xorg \
    libx11-dev libxext-dev libbsd-dev \
    valgrind python3-pip pipx

ENV PATH="/root/.local/bin:${PATH}"

RUN pipx install norminette

# Utilisation de WORKDIR à la place d'un cd barbare dans le CMD
WORKDIR /project

CMD ["/bin/bash"]