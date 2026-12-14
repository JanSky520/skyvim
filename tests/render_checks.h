static void assertMakeHighlight(int y, const char *text, unsigned char color) {
    const erow *row = &E.row[y];
    const char *at = strstr(row->chars, text);
    assert(at && row->hl && row->hlSize == row->size);
    for (size_t i = 0; text[i]; i++) assert(row->hl[(at - row->chars) + i] == color);
}

static void testMakeHighlights(void) {
    const char *names[] = {
        "src.v1/Makefile", "makefile", "GNUmakefile", "BSDmakefile", "Makefile.in",
        "Makefile.am", "Makefile.local", "rules.mk", "build.MAK", "config.make"
    };
    for (size_t i = 0; i < sizeof(names) / sizeof(*names); i++)
        assert(editorSyntaxLanguageForFilename(names[i]) == SYNTAX_MAKE);
    assert(editorSyntaxLanguageForFilename("Makefile/notes.txt") == SYNTAX_NONE);
    assert(editorSyntaxLanguageForFilename("CMakeLists.txt") == SYNTAX_NONE);
    assert(editorSyntaxLanguageForFilename("Makefile.md") == SYNTAX_MARKDOWN);

    initEditor();
    G.screenrows = 24;
    G.screencols = 100;
    E.filename = strdup("Makefile");
    assert(E.filename && editorInitTreeSitter() == 1);
    const char *lines[] = {
        "# build", "CC ?= cc", "SRC := $(wildcard $(DIR)/*.c)", "OBJ := $(SRC:.c=.o)",
        "ifdef DEBUG", "-include debug.mk", "endif", ".PHONY: all clean", "all: $(OBJ) | out",
        "\t@$(CC) ${CFLAGS} $< $^ -o $@", "HASH := \\# $(shell printf '#') # note $(CC)"
    };
    for (size_t i = 0; i < sizeof(lines) / sizeof(*lines); i++)
        editorInsertRow(E.numrows, lines[i], strlen(lines[i]));
    editorUpdateSyntax();
    assert(E.syntaxTree && !ts_node_has_error(ts_tree_root_node(E.syntaxTree)));
    assertMakeHighlight(0, "# build", HL_COMMENT);
    assertMakeHighlight(1, "CC", HL_CONSTANT);
    assertMakeHighlight(1, "?=", HL_OPERATOR);
    assertMakeHighlight(2, "wildcard", HL_FUNCTION);
    assertMakeHighlight(2, "$(DIR)", HL_CONSTANT);
    assertMakeHighlight(3, "SRC", HL_CONSTANT);
    assertMakeHighlight(4, "ifdef", HL_KEYWORD);
    assertMakeHighlight(5, "-include", HL_PREPROCESSOR);
    assertMakeHighlight(7, ".PHONY", HL_TYPE);
    assertMakeHighlight(8, "all", HL_TYPE);
    assertMakeHighlight(8, "out", HL_PROPERTY);
    assertMakeHighlight(9, "$(CC)", HL_CONSTANT);
    assertMakeHighlight(9, "${CFLAGS}", HL_CONSTANT);
    assertMakeHighlight(9, "$<", HL_CONSTANT);
    assertMakeHighlight(9, "$^", HL_CONSTANT);
    assertMakeHighlight(9, "$@", HL_CONSTANT);
    assertMakeHighlight(9, "-o", HL_MAKE_TEXT);
    assertMakeHighlight(10, "\\#", HL_MAKE_TEXT);
    assertMakeHighlight(10, "shell", HL_FUNCTION);
    assertMakeHighlight(10, "'#'", HL_MAKE_TEXT);
    assertMakeHighlight(10, "# note $(CC)", HL_COMMENT);

    editorRowInsertChar(&E.row[2], 0, "#", 1);
    editorUpdateSyntax();
    assertMakeHighlight(2, "$(DIR)", HL_COMMENT);
    editorRowDelChar(&E.row[2], 0);
    editorUpdateSyntax();
    assertMakeHighlight(2, "$(DIR)", HL_CONSTANT);
    editorFreeBuffer();
}

static void testGuideAnimation(void) {
    if (!INDENT_GUIDES) return;
    initEditor();
    G.screenrows = 24;
    G.screencols = 100;
    E.filename = strdup("guide.c");
    assert(E.filename && editorInitTreeSitter());
    const char *lines[] = {"void f(int x) {", "    if (x) {", "        x++;", "    }", "}"};
    for (size_t i = 0; i < sizeof(lines) / sizeof(*lines); i++)
        editorInsertRow(E.numrows, lines[i], strlen(lines[i]));
    editorUpdateSyntax();
    E.cy = 2;
    E.cx = 8;
    editorGuideUpdate(1, 1000);
    assert(E.guide.first == 2 && E.guide.end == 3 && E.guide.column == 4);
    assert(!editorGuideOnRow(&E.guide, 1) && !editorGuideOnRow(&E.guide, 3));
    int opacity = editorGuideOpacity(&E.guide, 2), changes = 0;
    assert(opacity > 0);
    if (!INDENT_ANIMATION_MS) assert(opacity == 100);
    int duration = E.guide.duration;
    assert(duration <= INDENT_ANIMATION_MS && duration <= GUIDE_FADE_MS);
    for (int t = GUIDE_FRAME_INTERVAL_MS; t < duration; t += GUIDE_FRAME_INTERVAL_MS) {
        editorGuideUpdate(0, 1000 + t);
        int next = editorGuideOpacity(&E.guide, 2);
        assert(next >= opacity && next < 100);
        changes += next > opacity;
        opacity = next;
    }
    if (INDENT_ANIMATION_MS >= GUIDE_FADE_MS) assert(changes >= 6);
    editorGuideUpdate(0, 1000 + duration);
    assert(editorGuideOpacity(&E.guide, 2) == 100);

    E.cy = 1;
    E.cx = 4;
    editorGuideUpdate(0, 2000);
    assert(E.guide.first == 1 && E.guide.end == 4 && E.guide.column == 0);
    if (INDENT_ANIMATION_MS > GUIDE_FADE_MS) {
        assert(E.guide.duration > duration);
        assert(editorGuideOnRow(&E.guide, 1) && !editorGuideOnRow(&E.guide, 3));
    }
    editorGuideUpdate(0, 2000 + E.guide.duration);
    assert(editorGuideOpacity(&E.guide, 3) == 100);
    editorInsertRow(3, "", 0);
    editorUpdateSyntax();
    editorGuideUpdate(1, 3000);
    assert(E.guide.end == 5 && editorGuideOpacity(&E.guide, 4) == 100);
    editorFreeBuffer();
}

static void testMarkdownInlineRendering(void) {
    initEditor();
    G.screenrows = 24;
    G.screencols = 100;
    E.filename = strdup("inline.md");
    assert(E.filename && editorInitTreeSitter());
    const char *lines[] = {
        "普通段落", "plain words", "", "a ==highlight== b", "", "a **bold**",
        "", "foo  ", "bar", "", "  $$ ", "a^2", "$$", "", "term", ": definition"
    };
    for (size_t i = 0; i < sizeof(lines) / sizeof(*lines); i++)
        editorInsertRow(E.numrows, lines[i], strlen(lines[i]));
    editorUpdateSyntax();
    assert(!E.row[0].mdPaint && !E.row[1].mdPaint);
    assert(E.row[3].hl && E.row[3].hl[4] == HL_MD_HIGHLIGHT);
    assert(E.row[5].hl && E.row[5].hl[4] == HL_MD_STRONG);
    assert(E.row[7].hl && E.row[7].hl[3] == HL_MD_MARKER);
    assert(markdownMathBlockAt(10) == 1 && markdownMathBlockAt(11) == 2);
    assert(E.row[15].mdPaint && E.row[15].mdPaint->definition);

    /* Adding emphasis across rows must re-enable inline parsing. */
    editorRowInsertChar(&E.row[0], 0, "**", 2);
    editorRowInsertChar(&E.row[1], E.row[1].size, "**", 2);
    editorUpdateSyntax();
    assert(E.row[0].hl && E.row[0].hl[2] == HL_MD_STRONG);
    assert(E.row[1].hl && E.row[1].hl[0] == HL_MD_STRONG);
    editorFreeBuffer();
}

static void testMarkdownImageEdit(void) {
    char directory[] = "/tmp/skyvim-image-test.XXXXXX", path[PATH_MAX], doc[PATH_MAX];
    assert(mkdtemp(directory) && filesJoin(path, directory, "b.png") && filesJoin(doc, directory, "demo.md"));
    /* Only the header is read while measuring the preview. */
    unsigned char png[] = {
        137, 'P', 'N', 'G', 13, 10, 26, 10, 0, 0, 0, 13, 'I', 'H', 'D', 'R',
        0, 0, 0, 1, 0, 0, 0, 1, 8, 2, 0, 0, 0
    };
    FILE *stream = fopen(path, "wb");
    assert(stream && fwrite(png, 1, sizeof(png), stream) == sizeof(png) && fclose(stream) == 0);
    initEditor();
    int graphics = kittyGraphics;
    kittyGraphics = 1;
    G.screenrows = 24;
    G.screencols = 100;
    E.filename = strdup(doc);
    assert(E.filename && editorInitTreeSitter());
    const char *lines[] = {"![direct](a.png)", "", "![link][id]", "", "[id]: a.png"};
    for (size_t i = 0; i < sizeof(lines) / sizeof(*lines); i++)
        editorInsertRow(E.numrows, lines[i], strlen(lines[i]));
    editorUpdateSyntax();
    assert(!editorMarkdownImageAt(0) && !editorMarkdownImageAt(2));
    for (int y = 0; y <= 4; y += 4) {
        erow *row = &E.row[y];
        int at = (int)(strstr(row->chars, "a.png") - row->chars);
        editorRowDelChar(row, at);
        editorRowInsertChar(row, at, "b", 1);
        if (y == 4) {
            char dest[MD_LINK_MAX];
            assert(mdNavReference("id", dest) && !strcmp(dest, "b.png"));
        }
        editorUpdateSyntax();
        assert(editorMarkdownImageAt(0));
        assert(!!editorMarkdownImageAt(2) == (y == 4));
    }
    kittyGraphics = graphics;
    editorFreeBuffer();
    assert(unlink(path) == 0 && rmdir(directory) == 0);
}

static void testMarkdownTableRendering(void) {
    initEditor();
    G.screenrows = 24;
    G.screencols = 100;
    E.filename = strdup("table.md");
    assert(E.filename && editorInitTreeSitter());
    const char *rows[] = {"|x|y|", "|:---:|:---:|", "|:rocket:|abc|", "|中|123|", "|today|ok|"};
    for (size_t i = 0; i < sizeof(rows) / sizeof(*rows); i++)
        editorInsertRow(E.numrows, rows[i], strlen(rows[i]));
    for (int pass = 0; pass < 3; pass++) {
        if (pass) editorCommandMarkdownView(CMD_MD_EXT);
        editorUpdateSyntax();
        int width = !E.mdExtensionsOff && utf8Width(0x1f680) > 0 ? 15 : 18;
        for (int y = 0; y < E.numrows; y++) {
            erow *row = &E.row[y];
            assert(row->mdPaint && row->mdPaint->tableWidth == width);
            markdownIterator it = {0};
            markdownDisplayUnit unit;
            while (editorMarkdownNext(row, &it, &unit)) {}
            assert(it.rx == width);
        }
    }
    editorFreeBuffer();
}

static void testDashboard(void) {
    assert(!bufferCount);
    initEditor();
    for (int cols = 1; cols <= 100; cols++) {
        G.screencols = cols;
        for (int rows = 2; rows <= 40; rows++) {
            dashboardLayout view = editorDashboardLayout(rows);
            assert(view.top >= 1 && view.top + view.logoRows - 1 <= rows);
            assert(view.left >= 1 && view.left + view.width - 1 <= cols);
            if (!view.actions) continue;
            int last = view.firstAction + (view.actions - 1) * view.step;
            assert(view.firstAction >= view.top + view.logoRows && last <= rows);
            if (view.directoryRow) assert(view.directoryRow > last && view.directoryRow <= rows);
        }
    }
    G.screencols = 80;
    G.terminalrows = 24;
    G.screenrows = 21;
    abuf frame = {0};
    editorDrawDashboard(&frame, G.terminalrows - 1);
    abAppend(&frame, "", 1);
    assert(strstr(frame.b, "Browse files") && strstr(frame.b, "Keymaps"));
    assert(!strstr(frame.b, MOCHA_MANTLE_BG) && !strstr(frame.b, MOCHA_SURFACE_BG));
    free(frame.b);
    assert(dashboardDrawn.step == 2 && dashboardDrawn.actions == DASHBOARD_ACTIONS);
    screenChanged = 0;

    /* A blank line between actions must not behave like a button. */
    G.mousex = dashboardDrawn.left + 3;
    G.mousey = dashboardDrawn.firstAction + 1;
    editorProcessKeypress(MOUSE_CLICK);
    assert(E.mode == MODE_NORMAL && !editorFilesActive());
    G.mousey++;
    editorProcessKeypress(MOUSE_CLICK);
    assert(E.mode == MODE_COMMAND && !strcmp(E.command, "edit "));
    editorProcessKeypress('f');
    assert(!strcmp(E.command, "edit f") && !editorFilesActive());
    editorProcessKeypress(27);
    editorProcessKeypress('j');
    editorProcessKeypress(ARROW_DOWN);
    editorProcessKeypress('k');
    editorProcessKeypress('\r');
    assert(E.mode == MODE_COMMAND && !strcmp(E.command, "edit "));
    editorProcessKeypress(27);
    editorProcessKeypress(ARROW_UP);
    assert(!dashboardSelected);
    editorProcessKeypress('?');
    assert(editorHelpActive());
    editorProcessKeypress(27);
    editorProcessKeypress(' ');
    editorProcessKeypress('k');
    assert(editorHelpActive());
    editorProcessKeypress(27);
    assert(!bufferCount && !E.filename && !editorHelpActive());
    editorFreeBuffer();
}

static void testSearchRepaint(void) {
    char directory[] = "/tmp/skyvim-render-test.XXXXXX";
    char path[PATH_MAX];
    assert(mkdtemp(directory) && filesJoin(path, directory, "example.c"));
    int saved = dup(STDOUT_FILENO), sink = open("/dev/null", O_WRONLY);
    assert(saved >= 0 && sink >= 0 && dup2(sink, STDOUT_FILENO) >= 0);
    close(sink);
    G.terminalrows = 27;
    G.screenrows = 24;
    G.screencols = 100;
    assert(!bufferCount && editorEditPath(path) == 0);
    const char *code = "int f(void) { return 0; }";
    editorInsertRow(0, code, strlen(code));
    editorInsertRow(1, "int x;", 6);
    E.mode = MODE_SEARCH;
    strcpy(E.search, "return");
    E.searchLen = 6;
    E.matchY = 0;
    E.matchX = 14;

    /* Defer the bracket index until after the first frame. A second draw
       of the same rows should have nothing left to flush to the terminal. */
    E.bracketScan.resumeAt = INT64_MAX;
    editorRefreshEditor();
    assert(E.row[0].hl && E.row[0].hl[5] == HL_BRACKET);
    E.bracketScan.resumeAt = 1;
    editorRefreshEditor();
    assert(E.row[0].hl[5] == HL_RAINBOW_0);
    abuf frame = {0};
    editorDrawRows(&frame, 0, 2);
    assert(!frame.len);

    /* Editing another row clears only the current-match emphasis. */
    E.mode = MODE_INSERT;
    E.cy = 1;
    editorRefreshEditor();
    assert(E.matchY == 0);
    editorRowInsertChar(&E.row[1], 4, "y", 1);
    editorRefreshEditor();
    assert(E.matchY == -1 && E.searchLen == 6);
    editorDrawRows(&frame, 0, 2);
    assert(!frame.len);
    free(frame.b);
    editorCloseBuffer(0, 1);
    assert(dup2(saved, STDOUT_FILENO) >= 0);
    close(saved);
    assert(rmdir(directory) == 0);
}

static void testGitSigns(void) {
    initEditor();
    E.filename=strdup("notes.txt");
    E.canonicalPath=strdup("/tmp/notes.txt");
    assert(E.filename && E.canonicalPath);
    strcpy(gitView.path,E.canonicalPath);
    strcpy(gitView.branch,"feature/中文");
    gitView.owner=E.navigationId;
    const char base[]="zero\r\none\r\ntwo\r\nthree\r\nfour\r\nfive\r\nsix\r\n";
    abAppend(&gitView.base,base,sizeof(base)-1);
    assert(gitIndexBlob());
    gitView.ready=1;
    const char *lines[]={"ZERO","one","two","extra","three","five","six"};
    for (int i=0;i<7;i++) editorInsertRowWithMetrics(i,lines[i],strlen(lines[i]),EOL_LF,NULL);
    gitUpdateDiff();
    gitDiff *diff=&gitView.diff;
    assert(diff->added==1 && diff->changed==1 && diff->removed==1);
    assert(diff->signs[0]==GIT_CHANGE && diff->signs[3]==GIT_ADD && diff->signs[4]==GIT_DELETE);
    abuf status={0};
    for (int width=0;width<=80;width++) {
        status.len=0;
        int measured=gitStatus(NULL,width);
        assert(measured<=width && gitStatus(&status,width)==measured);
    }
    abAppend(&status,"",1);
    assert(strstr(status.b,"feature/中文") && strstr(status.b,"+1 ") && strstr(status.b,"~1 ") && strstr(status.b,"-1 "));
    free(status.b);

    editorDelRow(3);
    editorInsertRowWithMetrics(4,"four",4,EOL_LF,NULL);
    editorDelRow(0);
    gitUpdateDiff();
    assert(!diff->added && !diff->changed && diff->removed==1 && diff->signs[0]==GIT_TOP_DELETE);
    editorInsertRowWithMetrics(0,"zero",4,EOL_LF,NULL);
    gitUpdateDiff();
    assert(!diff->added && !diff->changed && !diff->removed);
    editorSetRowEol(&E.row[6],EOL_NONE);
    gitUpdateDiff();
    assert(diff->changed==1 && diff->signs[6]==GIT_CHANGE);
    while (E.numrows) editorDelRow(E.numrows-1);
    gitUpdateDiff();
    assert(diff->removed==7 && diff->signs[0]==GIT_TOP_DELETE);
    gitReset();
    editorFreeBuffer();
}

static void testRenderChecks(void) {
    testGitSigns();
    testMakeHighlights();
    testGuideAnimation();
    testMarkdownInlineRendering();
    testMarkdownTableRendering();
    testMarkdownImageEdit();
    testDashboard();
    testSearchRepaint();
}
