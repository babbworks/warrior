/**
 * example_ai.c - Example AI plugin skeleton
 *
 * Demonstrates how to implement an AI backend plugin.
 * This example shows the structure but doesn't implement actual AI.
 */

#include <stdio.h>
<stdlib.h>
#include <string.h>
#include "../../src/plugins/plugin.h"

/* Plugin private data */
struct ai_plugin_data {
    char *model_name;
    int context_size;
    int query_count;
};

/**
 * Initialize AI plugin
 */
static int ai_init(struct warrior_context *ctx, void **plugin_data)
{
    struct ai_plugin_data *data;

    warrior_plugin_info(ctx, "example-ai", "Initializing example AI plugin");

    data = calloc(1, sizeof(*data));
    if (!data) {
        return WARRIOR_ENOMEM;
    }

    /* Get configuration */
    data->model_name = strdup(
        warrior_plugin_config_get_string(ctx, "example-ai", "model",
                                        "example-model-7b"));
    data->context_size = warrior_plugin_config_get_int(ctx, "example-ai",
                                                       "context_size", 4096);
    data->query_count = 0;

    *plugin_data = data;
    return WARRIOR_OK;
}

/**
 * Cleanup AI plugin
 */
static int ai_cleanup(struct warrior_context *ctx, void *plugin_data)
{
    struct ai_plugin_data *data = plugin_data;

    warrior_plugin_info(ctx, "example-ai", "Cleaning up example AI plugin");

    if (data) {
        free(data->model_name);
        free(data);
    }

    return WARRIOR_OK;
}

/**
 * Query AI with context
 */
static int ai_query(struct warrior_context *ctx, void *plugin_data,
                   const char *prompt, char **response)
{
    struct ai_plugin_data *data = plugin_data;
    char *working_dir = NULL;
    struct warrior_history_entry *recent_commands = NULL;
    char *context_buffer = NULL;
    size_t context_len = 0;

    warrior_plugin_info(ctx, "example-ai", "Processing query: %s", prompt);

    /* Check security policy for AI access */
    if (!warrior_policy_check(ctx, "ai:query", "example-ai")) {
        warrior_plugin_error(ctx, "example-ai", "Policy denied AI query");
        return WARRIOR_EPOLICY;
    }

    /* Build context from session state */

    /* 1. Get working directory */
    if (warrior_plugin_get_working_directory(ctx, &working_dir) == WARRIOR_OK) {
        warrior_plugin_debug(ctx, "example-ai", "Working directory: %s",
                           working_dir);
    }

    /* 2. Get recent command history */
    if (warrior_plugin_get_recent_commands(ctx, 5, &recent_commands) == WARRIOR_OK) {
        warrior_plugin_debug(ctx, "example-ai", "Retrieved command history");
    }

    /* 3. Build context string */
    context_len = snprintf(NULL, 0,
        "Context:\n"
        "Working Directory: %s\n"
        "Recent Commands: [see history]\n"
        "\n"
        "User Query: %s\n",
        working_dir ? working_dir : "(unknown)",
        prompt
    );

    context_buffer = malloc(context_len + 1);
    if (!context_buffer) {
        free(working_dir);
        return WARRIOR_ENOMEM;
    }

    snprintf(context_buffer, context_len + 1,
        "Context:\n"
        "Working Directory: %s\n"
        "Recent Commands: [see history]\n"
        "\n"
        "User Query: %s\n",
        working_dir ? working_dir : "(unknown)",
        prompt
    );

    /* 4. In a real implementation, send context_buffer to AI model */
    /* For this example, we just return a mock response */

    *response = strdup("This is a mock AI response. "
                      "A real implementation would call an actual AI model here.");

    /* Update stats */
    data->query_count++;

    /* Audit log */
    warrior_audit_log(ctx, "AI query processed: %s", prompt);

    /* Cleanup */
    free(working_dir);
    free(context_buffer);

    return WARRIOR_OK;
}

/**
 * Stream AI response (optional)
 */
static int ai_query_stream(struct warrior_context *ctx, void *plugin_data,
                          const char *prompt,
                          void (*callback)(const char *chunk, void *user_data),
                          void *user_data)
{
    /* For streaming responses, would call callback multiple times */
    /* with chunks of the response */

    const char *chunks[] = {
        "This is ",
        "a streaming ",
        "response ",
        "example."
    };

    for (size_t i = 0; i < sizeof(chunks)/sizeof(chunks[0]); i++) {
        callback(chunks[i], user_data);
    }

    return WARRIOR_OK;
}

/**
 * Get model information
 */
static const char *ai_get_model_name(void *plugin_data)
{
    struct ai_plugin_data *data = plugin_data;
    return data->model_name;
}

static int ai_get_context_size(void *plugin_data)
{
    struct ai_plugin_data *data = plugin_data;
    return data->context_size;
}

/**
 * Main invoke handler for AI plugin
 */
static int ai_invoke(struct warrior_context *ctx, void *plugin_data,
                    int argc, char **argv)
{
    char *response = NULL;
    int ret;

    if (argc < 2) {
        fprintf(stderr, "Usage: ai <query>\n");
        return WARRIOR_EINVAL;
    }

    /* Join all arguments into single query */
    size_t total_len = 0;
    for (int i = 1; i < argc; i++) {
        total_len += strlen(argv[i]) + 1;  /* +1 for space/null */
    }

    char *query = malloc(total_len);
    if (!query) {
        return WARRIOR_ENOMEM;
    }

    char *p = query;
    for (int i = 1; i < argc; i++) {
        size_t len = strlen(argv[i]);
        memcpy(p, argv[i], len);
        p += len;
        if (i < argc - 1) {
            *p++ = ' ';
        }
    }
    *p = '\0';

    /* Execute query */
    ret = ai_query(ctx, plugin_data, query, &response);

    if (ret == WARRIOR_OK && response) {
        printf("%s\n", response);
        free(response);
    }

    free(query);
    return ret;
}

/**
 * AI plugin definition using extended interface
 */
static struct warrior_ai_plugin ai_plugin = {
    .base = {
        WARRIOR_PLUGIN_NAME("example-ai"),
        WARRIOR_PLUGIN_VERSION("1.0.0"),
        WARRIOR_PLUGIN_DESC("Example AI backend plugin"),
        WARRIOR_PLUGIN_CAPS(WARRIOR_CAP_AI_BACKEND | WARRIOR_CAP_NEEDS_NETWORK),

        .init = ai_init,
        .cleanup = ai_cleanup,
        .invoke = ai_invoke,
        .on_event = NULL,
        .save_state = NULL,
        .restore_state = NULL,
        .priv = NULL
    },

    .query = ai_query,
    .query_stream = ai_query_stream,
    .get_model_name = ai_get_model_name,
    .get_context_size = ai_get_context_size
};

/**
 * Plugin registration
 */
WARRIOR_PLUGIN_REGISTER(ai_plugin.base);
