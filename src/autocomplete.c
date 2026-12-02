#include "state.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *word;
    const char *kind;
} AcEntry;

static const AcEntry PY_ENTRIES[] = {
    {"print()", "fn"}, {"input()", "fn"}, {"len()", "fn"}, {"range()", "fn"},
    {"enumerate()", "fn"}, {"zip()", "fn"}, {"isinstance()", "fn"},
    {"open()", "fn"}, {"sorted()", "fn"}, {"reversed()", "fn"},
    {"sum()", "fn"}, {"min()", "fn"}, {"max()", "fn"}, {"any()", "fn"},
    {"all()", "fn"}, {"abs()", "fn"}, {"round()", "fn"}, {"type()", "fn"},
    {"super()", "fn"}, {"str()", "type"}, {"int()", "type"},
    {"float()", "type"}, {"bool()", "type"}, {"list()", "type"},
    {"dict()", "type"}, {"set()", "type"}, {"tuple()", "type"},
    {"bytes()", "type"}, {"def ", "kw"}, {"class ", "kw"},
    {"import ", "kw"}, {"from ", "kw"}, {"return ", "kw"},
    {"async def ", "kw"}, {"await ", "kw"}, {"with ", "kw"},
    {"lambda ", "kw"}, {"yield ", "kw"}, {"raise ", "kw"},
    {"elif ", "kw"}, {"except ", "kw"}, {"finally:", "kw"},
    {"True", "const"}, {"False", "const"}, {"None", "const"},
    {"Exception", "exc"}, {"ValueError", "exc"}, {"TypeError", "exc"},
    {"KeyError", "exc"}, {"IndexError", "exc"},
    {"if __name__ == \"__main__\":", "snip"},
    {NULL, NULL}
};

static const AcEntry C_ENTRIES[] = {
    {"printf()", "fn"}, {"fprintf()", "fn"}, {"sprintf()", "fn"},
    {"snprintf()", "fn"}, {"scanf()", "fn"}, {"malloc()", "fn"},
    {"calloc()", "fn"}, {"realloc()", "fn"}, {"free()", "fn"},
    {"memcpy()", "fn"}, {"memmove()", "fn"}, {"memset()", "fn"},
    {"strlen()", "fn"}, {"strcmp()", "fn"}, {"strncmp()", "fn"},
    {"strchr()", "fn"}, {"strstr()", "fn"}, {"sizeof()", "kw"},
    {"#include <stdio.h>", "inc"}, {"#include <stdlib.h>", "inc"},
    {"#include <string.h>", "inc"}, {"#define ", "pre"},
    {"struct ", "kw"}, {"typedef ", "kw"}, {"enum ", "kw"},
    {"return ", "kw"}, {"static ", "kw"}, {"const ", "kw"},
    {"size_t", "type"}, {"ssize_t", "type"}, {"uint8_t", "type"},
    {"uint32_t", "type"}, {"uint64_t", "type"}, {"int32_t", "type"},
    {"FILE", "type"}, {"NULL", "const"},
    {"int main(int argc, char **argv)", "snip"},
    {NULL, NULL}
};

static const AcEntry JAVA_ENTRIES[] = {
    {"System.out.println()", "fn"}, {"System.out.print()", "fn"},
    {"public static void main(String[] args)", "snip"},
    {"public class ", "kw"}, {"public ", "kw"}, {"private ", "kw"},
    {"protected ", "kw"}, {"class ", "kw"}, {"interface ", "kw"},
    {"extends ", "kw"}, {"implements ", "kw"}, {"return ", "kw"},
    {"@Override", "ann"}, {"ArrayList<>", "type"}, {"HashMap<>", "type"},
    {"HashSet<>", "type"}, {"String", "type"}, {"Integer", "type"},
    {"Boolean", "type"}, {"Double", "type"}, {"Optional", "type"},
    {"Scanner", "type"}, {"List", "type"}, {"Map", "type"}, {"Set", "type"},
    {"Object", "type"}, {"true", "const"}, {"false", "const"}, {"null", "const"},
    {NULL, NULL}
};

static const AcEntry LUA_ENTRIES[] = {
    {"local ", "kw"}, {"local function ", "kw"}, {"function ", "kw"},
    {"elseif ", "kw"}, {"return ", "kw"}, {"repeat", "kw"}, {"until ", "kw"},
    {"for k, v in pairs() do", "snip"}, {"for i, v in ipairs() do", "snip"},
    {"for i = 1, n do", "snip"},
    {"print()", "fn"}, {"require()", "fn"}, {"pairs()", "fn"},
    {"ipairs()", "fn"}, {"next()", "fn"}, {"type()", "fn"},
    {"tonumber()", "fn"}, {"tostring()", "fn"}, {"select()", "fn"},
    {"unpack()", "fn"}, {"pcall()", "fn"}, {"xpcall()", "fn"},
    {"error()", "fn"}, {"assert()", "fn"}, {"setmetatable()", "fn"},
    {"getmetatable()", "fn"}, {"rawget()", "fn"}, {"rawset()", "fn"},
    {"rawequal()", "fn"}, {"rawlen()", "fn"}, {"collectgarbage()", "fn"},
    {"load()", "fn"}, {"dofile()", "fn"}, {"loadfile()", "fn"},
    {"table.insert()", "fn"}, {"table.remove()", "fn"},
    {"table.concat()", "fn"}, {"table.sort()", "fn"},
    {"table.unpack()", "fn"}, {"table.pack()", "fn"},
    {"string.format()", "fn"}, {"string.sub()", "fn"},
    {"string.find()", "fn"}, {"string.match()", "fn"},
    {"string.gmatch()", "fn"}, {"string.gsub()", "fn"},
    {"string.len()", "fn"}, {"string.lower()", "fn"},
    {"string.upper()", "fn"}, {"string.rep()", "fn"},
    {"string.byte()", "fn"}, {"string.char()", "fn"},
    {"math.floor()", "fn"}, {"math.ceil()", "fn"}, {"math.abs()", "fn"},
    {"math.min()", "fn"}, {"math.max()", "fn"}, {"math.sqrt()", "fn"},
    {"math.random()", "fn"}, {"math.randomseed()", "fn"},
    {"math.huge", "const"}, {"math.pi", "const"},
    {"io.open()", "fn"}, {"io.read()", "fn"}, {"io.write()", "fn"},
    {"io.popen()", "fn"}, {"io.lines()", "fn"}, {"io.close()", "fn"},
    {"os.getenv()", "fn"}, {"os.execute()", "fn"}, {"os.time()", "fn"},
    {"os.date()", "fn"}, {"os.clock()", "fn"}, {"os.exit()", "fn"},
    {"coroutine.create()", "fn"}, {"coroutine.resume()", "fn"},
    {"coroutine.yield()", "fn"}, {"coroutine.status()", "fn"},
    {"coroutine.wrap()", "fn"}, {"debug.traceback()", "fn"},
    {"package.path", "var"}, {"package.cpath", "var"},
    {"true", "const"}, {"false", "const"}, {"nil", "const"},
    {"self", "var"}, {"_G", "var"}, {"_VERSION", "const"},
    {NULL, NULL}
};

static int is_ident(unsigned char c) {
    return isalnum(c) || c == '_' || c == '#' || c == '@';
}

static int ci_starts_with(const char *word, const char *prefix, int plen) {
    for (int i = 0; i < plen; i++) {
        if (!word[i]) return 0;
        if (tolower((unsigned char)word[i]) != tolower((unsigned char)prefix[i])) return 0;
    }
    return 1;
}

static void ac_add_item(const char *word, const char *kind, const char *prefix, int plen) {
    if (E.ac_count >= MAX_AC_ITEMS) return;
    if (!ci_starts_with(word, prefix, plen)) return;
    /* Skip exact identical single-word match without extra parens */
    if ((int)strlen(word) == plen && strncmp(word, prefix, (size_t)plen) == 0) return;

    for (int i = 0; i < E.ac_count; i++) {
        if (strcmp(E.ac_items[i], word) == 0) return;
    }
    snprintf(E.ac_items[E.ac_count], sizeof(E.ac_items[0]), "%s", word);
    snprintf(E.ac_kinds[E.ac_count], sizeof(E.ac_kinds[0]), "%s", kind);
    E.ac_count++;
}

static void ac_match_entry(const char *word, const char *kind,
                               const char *prefix, int plen,
                               const char *dprefix, int dplen, int dot_off) {
    if (dplen > 0 && ci_starts_with(word, dprefix, dplen)) {
        if ((int)strlen(word) > dot_off) {
            ac_add_item(word + dot_off, kind, prefix, plen);
            return;
        }
    }
    if (plen > 0) {
        ac_add_item(word, kind, prefix, plen);
    }
}

void ac_dismiss(void) {
    E.ac_visible = 0;
    E.ac_count = 0;
    E.ac_sel = 0;
    E.ac_prefix_len = 0;
}

void ac_refresh(Buffer *b, int force) {
    if (!b || b->cy < 0 || b->cy >= b->num_lines) {
        ac_dismiss();
        return;
    }
    if (!force && !E.cfg.auto_complete) {
        ac_dismiss();
        return;
    }

    Line *ln = &b->lines[b->cy];
    int end = b->cx;
    if (end > ln->size) end = ln->size;
    int start = end;
    while (start > 0 && is_ident((unsigned char)ln->chars[start - 1])) {
        start--;
    }

    int plen = end - start;
    int has_dot_ctx = (start >= 2 &&
                       (ln->chars[start - 1] == '.' || ln->chars[start - 1] == ':') &&
                       is_ident((unsigned char)ln->chars[start - 2]));

    int min_ch = E.cfg.autocomplete_min_chars > 0 ? E.cfg.autocomplete_min_chars : 2;
    if (!force && plen < min_ch) {
        ac_dismiss();
        return;
    }
    if (force && plen == 0 && !has_dot_ctx && E.lsp_ac_count == 0) {
        ac_dismiss();
        return;
    }
    if (plen > 48) {
        ac_dismiss();
        return;
    }

    char prefix[64];
    if (plen > 0) memcpy(prefix, ln->chars + start, (size_t)plen);
    prefix[plen] = '\0';

    char dprefix[96];
    int dplen = 0;
    int dot_off = 0;
    dprefix[0] = '\0';
    if (has_dot_ctx) {
        int dstart = start - 1;
        while (dstart > 0 && (is_ident((unsigned char)ln->chars[dstart - 1]) ||
                              ln->chars[dstart - 1] == '.' || ln->chars[dstart - 1] == ':')) {
            dstart--;
        }
        int cand_len = end - dstart;
        if (cand_len > 0 && cand_len < (int)sizeof(dprefix)) {
            memcpy(dprefix, ln->chars + dstart, (size_t)cand_len);
            dprefix[cand_len] = '\0';
            dplen = cand_len;
            dot_off = start - dstart;
        }
    }

    E.ac_count = 0;
    E.ac_sel = 0;
    E.ac_prefix_len = plen;

    /* Live LSP completion items take priority */
    for (int i = 0; i < E.lsp_ac_count && E.ac_count < MAX_AC_ITEMS; i++) {
        ac_add_item(E.lsp_ac_items[i],
                    E.lsp_ac_kinds[i][0] ? E.lsp_ac_kinds[i] : "lsp",
                    prefix, plen);
    }

    int syn = b->syntax_id;
    if (syn == SYN_PYTHON) {
        for (int i = 0; PY_ENTRIES[i].word; i++)
            ac_match_entry(PY_ENTRIES[i].word, PY_ENTRIES[i].kind, prefix, plen, dprefix, dplen, dot_off);
    } else if (syn == SYN_C) {
        for (int i = 0; C_ENTRIES[i].word; i++)
            ac_match_entry(C_ENTRIES[i].word, C_ENTRIES[i].kind, prefix, plen, dprefix, dplen, dot_off);
    } else if (syn == SYN_JAVA) {
        for (int i = 0; JAVA_ENTRIES[i].word; i++)
            ac_match_entry(JAVA_ENTRIES[i].word, JAVA_ENTRIES[i].kind, prefix, plen, dprefix, dplen, dot_off);
    } else if (syn == SYN_LUA) {
        for (int i = 0; LUA_ENTRIES[i].word; i++)
            ac_match_entry(LUA_ENTRIES[i].word, LUA_ENTRIES[i].kind, prefix, plen, dprefix, dplen, dot_off);
    } else if (syn == SYN_NONE) {
        /* Helpful defaults even before filetype is detected */
        for (int i = 0; PY_ENTRIES[i].word; i++)
            ac_match_entry(PY_ENTRIES[i].word, PY_ENTRIES[i].kind, prefix, plen, dprefix, dplen, dot_off);
        for (int i = 0; C_ENTRIES[i].word; i++)
            ac_match_entry(C_ENTRIES[i].word, C_ENTRIES[i].kind, prefix, plen, dprefix, dplen, dot_off);
    }

    /* Words loaded from installed plugins */
    for (int i = 0; i < E.num_plugin_words; i++) {
        if (E.plugin_words[i].lang_id == 0 || E.plugin_words[i].lang_id == syn) {
            ac_match_entry(E.plugin_words[i].word, E.plugin_words[i].kind, prefix, plen, dprefix, dplen, dot_off);
        }
    }

    /* Identifiers from current buffer */
    int max_scan = b->num_lines < 400 ? b->num_lines : 400;
    for (int r = 0; r < max_scan && E.ac_count < MAX_AC_ITEMS && plen > 0; r++) {
        Line *sl = &b->lines[r];
        int i = 0;
        while (i < sl->size && E.ac_count < MAX_AC_ITEMS) {
            if (isalpha((unsigned char)sl->chars[i]) || sl->chars[i] == '_') {
                int j = i;
                while (j < sl->size && (isalnum((unsigned char)sl->chars[j]) || sl->chars[j] == '_')) {
                    j++;
                }
                int wl = j - i;
                if (wl > plen && wl < 60) {
                    char wbuf[64];
                    memcpy(wbuf, sl->chars + i, (size_t)wl);
                    wbuf[wl] = '\0';
                    ac_add_item(wbuf, "var", prefix, plen);
                }
                i = j;
            } else {
                i++;
            }
        }
    }

    E.ac_visible = (E.ac_count > 0);
}

void ac_move(int delta) {
    if (!E.ac_visible || E.ac_count == 0) return;
    E.ac_sel = (E.ac_sel + delta + E.ac_count * 4) % E.ac_count;
}

void ac_accept(Buffer *b) {
    if (!E.ac_visible || E.ac_sel < 0 || E.ac_sel >= E.ac_count) return;
    const char *word = E.ac_items[E.ac_sel];
    int wlen = (int)strlen(word);

    for (int i = 0; i < E.ac_prefix_len; i++) {
        buf_backspace(b);
    }
    buf_insert_bytes(b, word, wlen);

    /* Place cursor inside () if completion ends with () */
    if (wlen >= 2 && word[wlen - 2] == '(' && word[wlen - 1] == ')') {
        b->cx--;
    }

    ac_dismiss();
}
