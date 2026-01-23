/**
 * example_hello.c - Example Warrior plugin
 *
 * Simple "hello world" plugin demonstrating the plugin interface.
 * Use this as a template for developing new plugins.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../src/plugins/plugin.h"

/* Plugin private data structure */
struct hello_plugin_data {
    int call_count;
    char *last_message;
};

/**
 * Initialize plugin
 */
static int hello_init(struct warrior_context *ctx, void **plugin_data)
{
    struct hello_plugin_data *data;

    warrior_plugin_info(ctx, "hello", "Initializing hello plugin");

    data = calloc(1, sizeof(*data));
    if (!data) {
        return WARRIOR_ENOMEM;
    }

    data->call_count = 0;
    data->last_message = NULL;

    *plugin_data = data;
    return WARRIOR_OK;
}

/**
 * Clean up plugin
 */
static int hello_cleanup(struct warrior_context *ctx, void *plugin_data)
{
    struct hello_plugin_data *data = plugin_data;

    warrior_plugin_info(ctx, "hello", "Cleaning up hello plugin");

    if (data) {
        free(data->last_message);
        free(data);
    }

    return WARRIOR_OK;
}

/**
 * Execute plugin command
 */
static int hello_invoke(struct warrior_context *ctx, void *plugin_data,
                       int argc, char **argv)
{
    struct hello_plugin_data *data = plugin_data;
    const char *message = "Hello, World!";

    /* Check security policy */
    if (!warrior_policy_check(ctx, "tool:execute", "hello")) {
        warrior_plugin_error(ctx, "hello", "Policy denied execution");
        return WARRIOR_EPOLICY;
    }

    /* Parse arguments */
    if (argc > 1) {
        message = argv[1];
    }

    /* Update state */
    data->call_count++;
    free(data->last_message);
    data->last_message = strdup(message);

    /* Print message */
    printf("%s (call #%d)\n", message, data->call_count);

    /* Log to audit trail */
    warrior_audit_log(ctx, "hello: %s", message);

    return WARRIOR_OK;
}

/**
 * Handle events (optional)
 */
static int hello_on_event(struct warrior_context *ctx, void *plugin_data,
                         struct warrior_event *event)
{
    struct hello_plugin_data *data = plugin_data;

    switch (event->type) {
    case WARRIOR_EVENT_COMMAND:
        warrior_plugin_debug(ctx, "hello", "Command event received");
        break;

    case WARRIOR_EVENT_TIMER:
        warrior_plugin_debug(ctx, "hello", "Timer event received");
        break;

    default:
        /* Ignore other events */
        break;
    }

    return WARRIOR_OK;
}

/**
 * Save plugin state
 */
static int hello_save_state(void *plugin_data, void **state, size_t *size)
{
    struct hello_plugin_data *data = plugin_data;
    size_t msg_len = data->last_message ? strlen(data->last_message) + 1 : 0;
    size_t total_size = sizeof(int) + msg_len;
    char *buf;

    buf = malloc(total_size);
    if (!buf) {
        return WARRIOR_ENOMEM;
    }

    /* Serialize state */
    memcpy(buf, &data->call_count, sizeof(int));
    if (msg_len > 0) {
        memcpy(buf + sizeof(int), data->last_message, msg_len);
    }

    *state = buf;
    *size = total_size;

    return WARRIOR_OK;
}

/**
 * Restore plugin state
 */
static int hello_restore_state(void *plugin_data, const void *state, size_t size)
{
    struct hello_plugin_data *data = plugin_data;
    const char *buf = state;

    if (size < sizeof(int)) {
        return WARRIOR_EINVAL;
    }

    /* Deserialize state */
    memcpy(&data->call_count, buf, sizeof(int));

    if (size > sizeof(int)) {
        size_t msg_len = size - sizeof(int);
        data->last_message = malloc(msg_len);
        if (data->last_message) {
            memcpy(data->last_message, buf + sizeof(int), msg_len);
        }
    }

    return WARRIOR_OK;
}

/**
 * Plugin definition
 */
static struct warrior_plugin hello_plugin = {
    WARRIOR_PLUGIN_NAME("hello"),
    WARRIOR_PLUGIN_VERSION("1.0.0"),
    WARRIOR_PLUGIN_DESC("Simple hello world plugin"),
    WARRIOR_PLUGIN_CAPS(0),  /* No special capabilities needed */

    .init = hello_init,
    .cleanup = hello_cleanup,
    .invoke = hello_invoke,
    .on_event = hello_on_event,
    .save_state = hello_save_state,
    .restore_state = hello_restore_state,
    .priv = NULL
};

/**
 * Plugin registration
 */
WARRIOR_PLUGIN_REGISTER(hello_plugin);
