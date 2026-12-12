
#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - creates a new session
 * @id: session identifier
 * @uid: user identifier
 * @data: session data
 * @data_len: length of session data
 *
 * Return: pointer to the new session, or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid,
                          const unsigned char *data, size_t data_len)
{
        session_t *s;

        if (!id || (data_len > 0 && !data))
                return NULL;

        s = malloc(sizeof(*s));
        if (!s)
                return NULL;

        s->id = malloc(strlen(id) + 1);
        if (!s->id)
        {
                free(s);
                return NULL;
        }

        strcpy(s->id, id);
        s->uid = uid;
        s->data = NULL;
        s->data_len = 0;

        if (data_len > 0)
        {
                s->data = malloc(data_len);
                if (!s->data)
                {
                        free(s->id);
                        free(s);
                        return NULL;
                }

                memcpy(s->data, data, data_len);
                s->data_len = data_len;
        }

        return s;
}

/**
 * session_set_data - updates session data
 * @s: session pointer
 * @data: new data
 * @data_len: new data length
 *
 * Return: 1 on success, 0 on failure
 */
int session_set_data(session_t *s, const unsigned char *data,
                     size_t data_len)
{
        unsigned char *tmp;

        if (!s || (data_len > 0 && !data))
                return 0;

        if (data_len == 0)
        {
                free(s->data);
                s->data = NULL;
                s->data_len = 0;
                return 1;
        }

        tmp = malloc(data_len);
        if (!tmp)
                return 0;

        memcpy(tmp, data, data_len);

        free(s->data);
        s->data = tmp;
        s->data_len = data_len;

        return 1;
}

/**
 * session_destroy - destroys a session
 * @s: session pointer
 *
 * Return: nothing
 */
void session_destroy(session_t *s)
{
        if (!s)
                return;

        free(s->id);
        free(s->data);
        free(s);
}

