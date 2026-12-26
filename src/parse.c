#include <common.h>
#include <spm/system.h>
#include <msl/stdio.h>
#include <msl/string.h>

extern "C" {

enum ParseValueType
{
    PARSE_VALUE_TYPE_STRING,
    PARSE_VALUE_TYPE_1,
    PARSE_VALUE_TYPE_INT,
    PARSE_VALUE_TYPE_FLOAT,
    PARSE_VALUE_TYPE_VEC3
};

void parseInit(const char * text, u32 length);
BOOL parsePush(const char * tag);
void parsePop(void);
void parsePopNext(void);
BOOL parseGet1Next(s32 type, void * ret);
BOOL parseTagGet1(const char * tag, s32 type, void * ret);

typedef struct
{
    const char * text;
    s32 startIdx[10];
    s32 endIdx[10];
    s32 depth;
} ParseWork;

static ParseWork work;
static char tagBuf[128];

void parseInit(const char * text, u32 length)
{
    work.text = text;
    work.depth = 0;
    work.startIdx[0] = 0;
    work.endIdx[0] = (s32)length;
}

static const char * getTag(const char * text, s32 startIdx, s32 endIdx)
{
    s32 i;
    s32 j = 0;

    for (i = startIdx; i < endIdx; i++)
    {
        if ((s8)text[i] != ' ' && (s8)text[i] != '\t' && (s8)text[i] != '\n' && (s8)text[i] != '\r')
        {
            tagBuf[j] = text[i];
            j++;
        }
        if (j >= 127)
            break;
        if (text[i] == '>')
            break;
    }
    tagBuf[j] = '\0';
    return tagBuf;
}

BOOL parsePush(const char * tag)
{
    s32 i;
    s32 n;
    const char * text;
    s32 state;
    s32 newStart;
    s32 nest;
    s32 newEnd;

    nest = 0;
    state = 0;
    text = work.text;
    i = work.startIdx[work.depth];
    n = work.endIdx[work.depth];

    for (; i < n; i++)
    {
        if (text[i] == '<')
        {
            if (text[i + 1] == '/')
            {
                nest--;
                if (state == 1 && nest == 0)
                {
                    for (; i < n; i++)
                    {
                        if (text[i] == '>')
                        {
                            i++;
                            break;
                        }
                    }
                    SPM_ASSERT_(120, i<=n, "end tag 終端がおかしい？");
                    newEnd = i;
                    state = 2;
                    break;
                }
            }
            else
            {
                if (state == 0 && nest == 0)
                {
                    if (strcmp(getTag(text, i, n), tag) == 0)
                    {
                        for (; i < n; i++)
                        {
                            if (text[i] == '>')
                                break;
                        }
                        SPM_ASSERT_(140, i<n, "start tag 終端がおかしい？");
                        state = 1;
                        newStart = i + 1;
                    }
                }
                nest++;
            }
        }
    }

    if (state != 2)
        return 0;

    {
        s32 depth = ++work.depth;
        work.startIdx[depth] = newStart;
        work.endIdx[depth] = newEnd;
    }
    return 1;
}

void parsePop(void)
{
    work.depth--;
}

void parsePopNext(void)
{
    parsePop();
    work.startIdx[work.depth] = work.endIdx[(u32)(work.depth + 1)];
}

BOOL parseGet1Next(s32 type, void * ret)
{
    s32 n;
    const char * text;
    s32 tokenStart;
    s32 tokenEnd;
    s32 i;
    s32 state;
    s32 depth;
    char * out = (char *)ret;
    s32 j;
    char * p;
    BOOL ok = 1;

    switch (type)
    {
        case PARSE_VALUE_TYPE_VEC3:
        {
            f32 * v = (f32 *)ret;
            ok *= parseGet1Next(PARSE_VALUE_TYPE_FLOAT, &v[0]);
            ok *= parseGet1Next(PARSE_VALUE_TYPE_FLOAT, &v[1]);
            ok *= parseGet1Next(PARSE_VALUE_TYPE_FLOAT, &v[2]);
            return ok;
        }
    }

    state = 0;
    text = work.text;
    depth = work.depth;
    i = work.startIdx[depth];
    n = work.endIdx[depth];

    for (; i < n; i++)
    {
        if (text[i] == '/' && text[i + 1] == '/')
        {
            for (; i < n; i++)
            {
                if ((s8)text[i] == 0x2f6e)
                    break;
            }
            continue;
        }
        if ((s8)text[i] == ' ' || (s8)text[i] == '\t' || (s8)text[i] == '\n' || (s8)text[i] == '\r')
            continue;

        tokenStart = i;
        state = 1;
        for (i++; i < n; i++)
        {
            if ((s8)text[i] == ' ' || (s8)text[i] == '\t' || (s8)text[i] == '\n' || (s8)text[i] == '\r' ||
                ((s8)text[i] == '/' && text[i + 1] == '/'))
            {
                tokenEnd = i;
                state = 2;
                break;
            }
        }
        break;
    }

    if (state <= 1)
        return 0;

    switch (type)
    {
        case PARSE_VALUE_TYPE_STRING:
            p = out;
            j = 0;
            for (i = tokenStart; i < n; i++)
            {
                if ((s8)text[i] == '"')
                {
                    for (i++; i < n; i++)
                    {
                        if (text[i] == '"')
                            break;
                        SPM_ASSERT_(294, j<64, "文字なが！");
                        *p++ = text[i];
                        j++;
                    }
                }
            }
            out[j] = '\0';
            work.startIdx[depth] = i;
            break;

        case PARSE_VALUE_TYPE_1:
            p = out;
            j = 0;
            for (i = tokenStart; i < n; i++)
            {
                if ((s8)text[i] == '"')
                {
                    for (i++; i < n; i++)
                    {
                        if (text[i] == '"')
                            break;
                        SPM_ASSERT_(314, j<256, "文字なが！");
                        *p++ = text[i];
                        j++;
                    }
                }
            }
            out[j] = '\0';
            work.startIdx[depth] = i;
            break;

        case PARSE_VALUE_TYPE_INT:
            sscanf(&text[tokenStart], "%d", ret);
            work.startIdx[depth] = tokenEnd;
            break;

        case PARSE_VALUE_TYPE_FLOAT:
            sscanf(&text[tokenStart], "%f", ret);
            work.startIdx[depth] = tokenEnd;
            break;

        default:
            SPM_ASSERT_(336, 0, "へんなデータタイプだー");
            break;
    }

    return 1;
}

BOOL parseTagGet1(const char * tag, s32 type, void * ret)
{
    if (parsePush(tag))
    {
        BOOL ok = parseGet1Next(type, ret);
        parsePop();
        return ok;
    }
    return 0;
}

}
