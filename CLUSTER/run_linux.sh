#!/usr/bin/env bash
set -euo pipefail

usage() {
    printf 'Uso: %s local|cluster /ruta/absoluta/programa [argumentos...]\n' "$0" >&2
    exit 2
}

[[ $# -ge 2 && $2 == /* && -x $2 ]] || usage
mode=$1
shift

export OMP_NUM_THREADS=2 OMP_DYNAMIC=FALSE OMP_PLACES=cores OMP_PROC_BIND=close
options=(
    --bind-to core -np 2
    -x OMP_NUM_THREADS -x OMP_DYNAMIC -x OMP_PLACES -x OMP_PROC_BIND
    --mca pml ob1 --mca btl self,sm,tcp
)

case "$mode" in
    local)
        options+=(--host "$(hostname):2" --map-by slot:PE=2)
        ;;
    cluster)
        : "${CLUSTER_REMOTE_HOST:?Indica la IPv4 de la laptop}"
        : "${CLUSTER_REMOTE_USER:?Indica el usuario SSH de la laptop}"
        : "${CLUSTER_LAN_CIDR:?Indica la subred IPv4 de los nodos}"
        CLUSTER_SSH_KEY=${CLUSTER_SSH_KEY:-$HOME/.ssh/id_ed25519_cluster}
        CLUSTER_KNOWN_HOSTS=${CLUSTER_KNOWN_HOSTS:-$HOME/.ssh/known_hosts_matrices_cluster}
        [[ -r $CLUSTER_SSH_KEY && -r $CLUSTER_KNOWN_HOSTS ]] || {
            printf 'No se pudo leer la clave SSH o el archivo de huellas verificadas.\n' >&2
            exit 2
        }
        options+=(
            --prefix /usr --host "$(hostname):2,$CLUSTER_REMOTE_HOST:1"
            --map-by ppr:1:node:PE=2 --wdir /tmp
            --prtemca plm_ssh_agent ssh
            --prtemca plm_ssh_args "-l $CLUSTER_REMOTE_USER -o BatchMode=yes -o IdentitiesOnly=yes -o StrictHostKeyChecking=yes -o UserKnownHostsFile=$CLUSTER_KNOWN_HOSTS -o ConnectTimeout=5 -i $CLUSTER_SSH_KEY"
            --prtemca prte_if_include "$CLUSTER_LAN_CIDR"
            --prtemca oob_tcp_dynamic_ipv4_ports 30000-30007
            --mca btl_tcp_if_include "$CLUSTER_LAN_CIDR"
            --mca btl_tcp_port_min_v4 30008 --mca btl_tcp_port_range_v4 24
        )
        ;;
    *) usage ;;
esac

exec mpirun "${options[@]}" "$@"
