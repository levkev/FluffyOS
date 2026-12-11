#include <flatpak.h>
#include <polkit/polkit.h>

#include <stdio.h>

static int report_error(const GError *error)
{
    g_printerr("%s\n", error->message);
    return 1;
}

static int choose_runtime_remote(FlatpakTransaction *transaction, const char *requesting_ref,
                                 const char *runtime_ref, const char *const *remotes, gpointer data)
{
    const char *origin = data;
    for (int index = 0; remotes[index] != NULL; ++index) {
        if (g_str_equal(remotes[index], origin)) {
            return index;
        }
    }
    return -1;
}

int main(int argc, char **argv)
{
    if (argc != 4) {
        g_printerr("Usage: fluffyos-flatpak-install REMOTE APPLICATION BRANCH\n");
        return 1;
    }

    const char *remote = argv[1];
    g_autofree char *ref = g_strdup_printf("app/%s/%s/%s", argv[2], flatpak_get_default_arch(), argv[3]);
    g_autoptr(GError) error = NULL;

    // Use the same shared system bus connection as libflatpak. Its system helper
    // checks this bus name again when deploying each ref.
    g_autoptr(GDBusConnection) bus = g_bus_get_sync(G_BUS_TYPE_SYSTEM, NULL, &error);
    if (!bus) {
        return report_error(error);
    }
    g_autoptr(PolkitAuthority) authority = polkit_authority_get_sync(NULL, &error);
    if (!authority) {
        return report_error(error);
    }
    g_autoptr(PolkitSubject) subject = polkit_system_bus_name_new(g_dbus_connection_get_unique_name(bus));
    g_autoptr(PolkitDetails) details = polkit_details_new();
    polkit_details_insert(details, "origin", remote);
    polkit_details_insert(details, "ref", ref);
    g_autoptr(PolkitAuthorizationResult) result = polkit_authority_check_authorization_sync(
        authority, subject, "org.freedesktop.Flatpak.app-install", details,
        POLKIT_CHECK_AUTHORIZATION_FLAGS_ALLOW_USER_INTERACTION, NULL, &error);
    if (!result) {
        return report_error(error);
    }
    if (!polkit_authorization_result_get_is_authorized(result)) {
        return polkit_authorization_result_get_dismissed(result) ? 3 : 2;
    }

    g_autoptr(FlatpakInstallation) installation = flatpak_installation_new_system(NULL, &error);
    if (!installation) {
        return report_error(error);
    }
    g_autoptr(FlatpakTransaction) transaction = flatpak_transaction_new_for_installation(installation, NULL, &error);
    if (!transaction || !flatpak_transaction_add_install(transaction, remote, ref, NULL, &error)) {
        return report_error(error);
    }
    flatpak_transaction_add_default_dependency_sources(transaction);
    g_signal_connect(transaction, "choose-remote-for-ref", G_CALLBACK(choose_runtime_remote), argv[1]);

    puts("authorized");
    fflush(stdout);
    if (!flatpak_transaction_run(transaction, NULL, &error)) {
        return report_error(error);
    }
    return 0;
}

