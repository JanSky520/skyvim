static void testBufferedKeys(void) {
    /* A complete Escape plus a plain key can be returned in two batches. */
    static const char keys[] = "\x1b:";
    memcpy(inputBuffer, keys, sizeof(keys) - 1);
    inputPos = 0;
    inputLen = sizeof(keys) - 1;
    assert(editorReadKey() == 27 && inputPos == inputLen && editorInputBuffered());
    assert(editorReadKey() == ':' && !editorInputBuffered());

    /* Focus returning to the shell cannot steal the editor's paste end. */
    assert(terminal.fd == -1 && !terminal.paneRows && !terminal.focused);
    terminal.fd = STDOUT_FILENO;
    terminal.paneRows = terminal.focused = pasteActive = 1;
    assert(!editorTerminalKey('x') && !editorTerminalKey(PASTE_END));
    assert(!terminal.input.len);
    terminal.fd = -1;
    terminal.paneRows = terminal.focused = pasteActive = 0;
}

static void testCursorWithoutHtmlPreview(void) {
    initEditor();
    E.syntaxLanguage = SYNTAX_HTML;
    editorMoveHtmlCursor(-1, 0);
    editorMoveHtmlCursor(0, 1);
    assert(E.cy == 0 && E.cx == 0);
    editorInsertRowWithMetrics(0, "中", 3, EOL_LF, NULL);
    editorMoveHtmlCursor(0, 1);
    assert(E.cy == 1 && E.cx == 0);
    editorMoveHtmlCursor(-1, 0);
    assert(E.cy == 0 && E.cx == 3);
    editorFreeBuffer();
}

static void checkSavedText(const char *expected) {
    FILE *f = tmpfile();
    size_t size = 0;
    assert(f && editorSaveText(fileno(f), &size) == 0);
    assert(size == strlen(expected) && size == E.textBytes);
    assert(lseek(fileno(f), 0, SEEK_SET) == 0);
    char *bytes = malloc(size + 1);
    assert(bytes && read(fileno(f), bytes, size + 1) == (ssize_t)size);
    assert(!memcmp(bytes, expected, size));
    free(bytes);
    fclose(f);
}

static void testPasteAndUndo(void) {
    initEditor();
    E.filename = strdup("paste.c");
    assert(E.filename && editorInitTreeSitter());
    E.eol = EOL_CRLF;
    editorInsertRowWithMetrics(0, "aZ", 2, EOL_LF, NULL);
    editorInsertRow(1, "tail", 4);
    editorUpdateSyntax();
    size_t original = E.syntaxBytes;
    E.mode = MODE_INSERT;
    E.cx = 1;
    editorProcessKeypress(PASTE_BEGIN);
    char first[8] = "b";
    size_t length = editorPasteEncode(first + 1, '\r');
    editorPasteBatch(first, 1 + length);
    assert(editorPasteEncode(first, '\n') == 0);
    const char *rows = "\n  <details>\n中文\n\tend";
    editorPasteBatch(rows, strlen(rows));
    editorProcessKeypress(PASTE_END);
    assert(E.numrows == 6 && E.cy == 4 && E.cx == 4);
    assert(E.undoCount == 1 && E.mdDetailsCandidates == 1 && E.row[2].firstNonblank == 2);
    assert(E.encodingCounts[ENCODING_UTF8] == 1 && E.row[4].eol == EOL_LF);
    checkSavedText("ab\r\n\r\n  <details>\r\n中文\r\n\tendZ\ntail");
    editorUpdateSyntax();
    assert(E.syntaxTree && ts_node_end_byte(ts_tree_root_node(E.syntaxTree)) == E.syntaxBytes);
    editorUndo();
    editorUpdateSyntax();
    assert(E.numrows == 2 && !E.cy && E.cx == 1 && !E.dirty);
    assert(E.syntaxTree && ts_node_end_byte(ts_tree_root_node(E.syntaxTree)) == original);
    assert(E.syntaxBytes == original && !E.mdDetailsCandidates && !E.encodingCounts[ENCODING_UTF8]);
    checkSavedText("aZ\ntail");
    editorFreeBuffer();

    initEditor();
    E.filename = strdup("empty.txt");
    E.mode = MODE_INSERT;
    editorProcessKeypress(PASTE_BEGIN);
    editorPasteBatch("\n\n", 2);
    editorPasteBatch("A\nB\n", 4);
    editorProcessKeypress(PASTE_END);
    checkSavedText("\n\nA\nB\n");
    editorUndo();
    assert(!E.numrows && !E.textBytes && !E.syntaxBytes && !E.dirty);
    /* The original combining mark must stay after both input batches. */
    editorInsertRow(0, "\xcc\x81!", 3);
    E.mode = MODE_INSERT;
    editorProcessKeypress(PASTE_BEGIN);
    editorPasteBatch("a", 1);
    editorPasteBatch("b", 1);
    editorProcessKeypress(PASTE_END);
    checkSavedText("ab\xcc\x81!");
    assert(E.cx == 4);
    editorUndo();
    checkSavedText("\xcc\x81!");
    editorFreeBuffer();
}

static void checkSearch(const char *term, int y, int x, int direction, int inclusive, int row, int col) {
    E.searchLen = snprintf(E.search, sizeof(E.search), "%s", term);
    editorTextSearchStart(y, x, direction, inclusive);
    while (E.textSearchJob.active) editorTextSearchPump();
    assert(E.matchY == row && E.matchX == col);
}

static void testSearchRanges(void) {
    initEditor();
    editorInsertRow(0, "aaaaa", 5);
    editorInsertRow(1, "aab", 3);
    for (int large = 0; large < 2; large++) {
        if (large) {
            size_t n = 300000;
            char *data = malloc(n);
            assert(data);
            memset(data, 'x', n);
            memcpy(data + 16383, "abc", 3);
            memcpy(data + n - 16385, "abc", 3);
            editorInsertRow(2, data, n);
            free(data);
            checkSearch("abc", 2, 0, 1, 1, 2, 16383);
            checkSearch("abc", 2, (int)n, -1, 0, 2, (int)n - 16385);
            checkSearch("xx", 2, 16382, -1, 1, 2, 16380);
            checkSearch("abc", 2, 16383, -1, 0, 2, (int)n - 16385);
            checkSearch("xxxxy", 2, 0, 1, 1, -1, -1);
        }
        checkSearch("aa", 0, 1, 1, 1, 0, 2);
        checkSearch("aa", 0, 3, -1, 0, 0, 2);
        checkSearch("aa", 0, 0, -1, 0, 1, 0);
        checkSearch("aa", 1, 0, 1, 0, 0, 0);
        checkSearch("aaa", 0, 2, 1, 1, 0, 0);
        checkSearch("aab", E.numrows, 0, -1, 0, 1, 0);
        checkSearch("aab", 1, 0, 1, 0, 1, 0);
        checkSearch("zzz", 1, 1, -1, 0, -1, -1);
    }
    editorBeginSearch();
    editorSearchAppend('q');
    assert(E.textSearchJob.active);
    editorProcessSearchKey(27);
    assert(!E.textSearchJob.active && !strstr(E.statusmsg, "Searching"));
    editorEnterHex();
    editorHexBeginSearch();
    editorHexSearchAppend('f');
    editorHexSearchAppend('f');
    assert(E.hexSearchJob.active);
    editorProcessHexSearchKey(27);
    assert(!E.hexSearchJob.active && !strstr(E.statusmsg, "Searching"));
    editorFreeBuffer();
}
