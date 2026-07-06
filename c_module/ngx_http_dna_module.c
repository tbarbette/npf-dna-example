#include <ngx_config.h>
#include <ngx_core.h>
#include <ngx_http.h>
#include <stdlib.h>

static char *ngx_http_dna(ngx_conf_t *cf, ngx_command_t *cmd, void *conf);
static ngx_int_t ngx_http_dna_handler(ngx_http_request_t *r);

static ngx_command_t ngx_http_dna_commands[] = {
    { ngx_string("dna"),
      NGX_HTTP_LOC_CONF|NGX_CONF_NOARGS,
      ngx_http_dna,
      0,
      0,
      NULL },
    ngx_null_command
};

static ngx_http_module_t ngx_http_dna_module_ctx = {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};

ngx_module_t ngx_http_dna_module = {
    NGX_MODULE_V1,
    &ngx_http_dna_module_ctx,
    ngx_http_dna_commands,
    NGX_HTTP_MODULE,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NGX_MODULE_V1_PADDING
};

static char *ngx_http_dna(ngx_conf_t *cf, ngx_command_t *cmd, void *conf) {
    ngx_http_core_loc_conf_t *clcf;
    clcf = ngx_http_conf_get_module_loc_conf(cf, ngx_http_core_module);
    clcf->handler = ngx_http_dna_handler;
    return NGX_CONF_OK;
}

static ngx_int_t ngx_http_dna_handler(ngx_http_request_t *r) {
    ngx_int_t rc;
    ngx_buf_t *b;
    ngx_chain_t out;
    ngx_str_t val;
    ngx_uint_t length = 1024;
    ngx_uint_t i;
    u_char *dna_str;
    const char bases[] = "ACGT";

    if (!(r->method & (NGX_HTTP_GET|NGX_HTTP_HEAD))) {
        return NGX_HTTP_NOT_ALLOWED;
    }

    rc = ngx_http_discard_request_body(r);
    if (rc != NGX_OK) {
        return rc;
    }

    if (r->args.len > 0) {
        if (ngx_http_arg(r, (u_char *) "l", 1, &val) == NGX_OK) {
            length = ngx_atoi(val.data, val.len);
            if (length == (ngx_uint_t) NGX_ERROR || length <= 0) {
                length = 1024;
            }
        }
    }

    r->headers_out.content_type_len = sizeof("text/plain") - 1;
    ngx_str_set(&r->headers_out.content_type, "text/plain");
    r->headers_out.status = NGX_HTTP_OK;
    r->headers_out.content_length_n = length;

    if (r->method == NGX_HTTP_HEAD) {
        rc = ngx_http_send_header(r);
        return rc;
    }

    b = ngx_create_temp_buf(r->pool, length);
    if (b == NULL) {
        return NGX_HTTP_INTERNAL_SERVER_ERROR;
    }

    dna_str = b->pos;
    for (i = 0; i < length; i++) {
        dna_str[i] = bases[rand() % 4];
    }
    b->last = b->pos + length;
    b->memory = 1;
    b->last_buf = (r == r->main) ? 1 : 0;
    b->last_in_chain = 1;

    out.buf = b;
    out.next = NULL;

    rc = ngx_http_send_header(r);
    if (rc == NGX_ERROR || rc > NGX_OK || r->header_only) {
        return rc;
    }

    return ngx_http_output_filter(r, &out);
}
