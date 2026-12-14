/* The two 64 KiB boundaries split a UTF-8 character and a CRLF pair. */
static void testHexTextRoundTrip(int paged) {
    const size_t block = 65536, length = block * 2 + 7;
    char *input = malloc(length);
    assert(input);
    memset(input, 'a', length);
    memcpy(input + block - 1, "中", 3);
    memcpy(input + 2 * block - 1, "\r\n\tfoo\nx", 8);
    initEditor();
    E.hexView = 1;
    if (paged) {
        FILE *source = tmpfile();
        assert(source && writeFull(fileno(source), input, length) == 0);
        int fd = dup(fileno(source));
        struct stat st;
        assert(fd >= 0 && fclose(source) == 0 && fstat(fd, &st) == 0);
        editorHexStorageInit(fd, &st, length);
    } else {
        editorHexReserve(length);
        memcpy(E.hexData, input, length);
        E.hexLen = length;
    }

    /* A failed conversion must leave the edits and their undo data intact. */
    E.hexPos = length - 1;
    undoRecording = activeBuffer;
    E.hexEditing = 1;
    editorProcessHexKey('f');
    editorProcessHexKey('f');
    undoRecording = NULL;
    editorUndoCommit();
    assert(E.dirty && E.undoCount == 1);
    uint64_t revision = E.mdRevision;
    editorLeaveHex();
    assert(E.hexView && E.dirty && E.undoCount == 1 && E.hexPos == length);
    assert(E.mdRevision == revision && !E.row && !E.textBytes && !E.numrows);
    assert(editorHexByte(length - 1) == 0xff);
    editorUndo();
    assert(!E.dirty && editorHexByte(length - 1) == 'x');

    editorHexReplace(length - 1, 'y');
    E.dirty = 1;
    E.hexPos = block * 2;
    editorLeaveHex();
    assert(!E.hexView && !E.hexData && !E.hexPaged && E.dirty);
    assert(E.numrows == 3 && E.textBytes == length && E.eol == EOL_CRLF);
    assert(E.cy == 0 && E.cx == E.row[0].size);
    assert(E.row[0].eol == EOL_CRLF && E.row[0].nonPrintable == 3 && E.row[0].multibyte == 1);
    assert(E.row[1].eol == EOL_LF && E.row[1].firstNonblank == 1);
    assert(E.row[2].eol == EOL_NONE && !strcmp(E.row[2].chars, "y"));
    editorEnterHex();
    assert(E.hexLen == length && E.hexPos == block * 2 - 1);
    char *output = malloc(length);
    assert(output && editorHexRead(0, output, length) == 0);
    input[length - 1] = 'y';
    assert(!memcmp(input, output, length));
    free(output);
    free(input);
    editorFreeBuffer();
}

static void testStorageChecks(void) {
    testHexTextRoundTrip(0);
    testHexTextRoundTrip(1);
    /* A binary marker after the probe should stop reading before EOF. */
    FILE *source = tmpfile();
    assert(source);
    int fd = fileno(source);
    char *text = malloc(65537);
    assert(text);
    memset(text, 'a', 65536);
    text[0] = '\r';
    text[1] = '\n';
    text[65536] = '\0';
    assert(writeFull(fd, text, 65537) == 0);
    assert(ftruncate(fd, 4 * 65536) == 0 && lseek(fd, 0, SEEK_SET) == 0);
    initEditor();
    assert(editorLoadText(fd) == 1 && !E.row);
    assert(!E.numrows && !E.textBytes && E.eol == EOL_LF);
    assert(lseek(fd, 0, SEEK_CUR) < 4 * 65536);
    editorFreeBuffer();
    free(text);
    fclose(source);
}
