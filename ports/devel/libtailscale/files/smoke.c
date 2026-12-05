// backport-toolkit overlay: post-destroot smoke test - links libtailscale.a the
// way an embedding program does (pkg-config --libs libtailscale) and runs it
// natively on 10.9: the Go runtime starts inside a C program, a server object
// is configured with every patched setter and closed again. Nothing goes on
// the network (tailscale_start is never called).
#include <stdio.h>
#include <string.h>
#include <tailscale.h>

int main(void) {
    char err[256];
    tailscale ts = tailscale_new();
    if (tailscale_set_no_logs_no_support() != 0) return 1;
    if (tailscale_set_dir(ts, "/tmp/libtailscale-smoke") != 0) return 2;
    if (tailscale_set_hostname(ts, "smoke") != 0) return 3;
    if (tailscale_set_advertise_tags(ts, "tag:a, tag:b") != 0) return 4;
    if (tailscale_set_logfd(ts, -1) != 0) return 5;
    if (tailscale_errmsg(ts, err, sizeof err) != 0) return 6;
    if (tailscale_close(ts) != 0) return 7;
    if (tailscale_close(ts) == 0) return 8;   // EBADF: closed servers are gone
    puts("libtailscale smoke ok");
    return 0;
}
