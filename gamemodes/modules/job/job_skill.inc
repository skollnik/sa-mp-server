// Every job with a skill counts its finished work the same way: five levels, each above the first adds to the pay.
#define JOB_SKILL_MAX           (5)
#define JOB_SKILL_BONUS         (10)

// Finished work a skill level needs, from level 1 up.
static const g_JobSkillNeeded[JOB_SKILL_MAX] = { 0, 20, 50, 100, 200 };

new g_JobDone[MAX_PLAYERS][E_JOB];
// The player and the job an admin is setting a skill for in /setskill.
new g_JobSkillTarget[MAX_PLAYERS];
new g_JobSkillTargetRace[MAX_PLAYERS];
new E_JOB:g_JobSkillJob[MAX_PLAYERS];
new E_JOB:g_JobSkillListed[MAX_PLAYERS][E_JOB];

stock JobSkill_Init()
{
    mysql_tquery(g_SQL,
        "CREATE TABLE IF NOT EXISTS `job_skills` (" \
        "`account_id` INT UNSIGNED NOT NULL, `job` TINYINT UNSIGNED NOT NULL, `done` INT NOT NULL DEFAULT 0," \
        "PRIMARY KEY (`account_id`, `job`)" \
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
    mysql_tquery(g_SQL, "ALTER TABLE `accounts` DROP COLUMN IF EXISTS `truck_tours`");
}

stock JobSkill_OnPlayerConnect(playerid)
{
    for (new E_JOB:job = JOB_NONE; job < E_JOB; job++)
    {
        g_JobDone[playerid][job] = 0;
    }
    g_JobSkillTarget[playerid] = INVALID_PLAYER_ID;
}

stock JobSkill_OnLoadAccount(playerid)
{
    new query[96];
    mysql_format(g_SQL, query, sizeof(query), "SELECT `job`, `done` FROM `job_skills` WHERE `account_id` = %d", g_Player[playerid][pDbId]);
    mysql_tquery(g_SQL, query, "OnJobSkillsLoaded", "dd", playerid, g_AccountRace[playerid]);
}

forward OnJobSkillsLoaded(playerid, race);
public OnJobSkillsLoaded(playerid, race)
{
    if (race != g_AccountRace[playerid])
    {
        return 1;
    }
    new job, done;
    for (new row = 0; row < cache_num_rows(); row++)
    {
        cache_get_value_name_int(row, "job", job);
        cache_get_value_name_int(row, "done", done);
        if (job > _:JOB_NONE && job < _:E_JOB)
        {
            g_JobDone[playerid][E_JOB:job] = done;
        }
    }
    return 1;
}

stock bool:JobSkill_Has(E_JOB:job)
{
    return job > JOB_NONE && job < E_JOB && g_JobInfo[job][jbSkillUnit][0] != EOS;
}

stock JobSkill_Level(playerid, E_JOB:job)
{
    new level = 1;
    while (level < JOB_SKILL_MAX && g_JobDone[playerid][job] >= g_JobSkillNeeded[level])
    {
        level++;
    }
    return level;
}

stock JobSkill_BonusPercent(playerid, E_JOB:job)
{
    return (JobSkill_Level(playerid, job) - 1) * JOB_SKILL_BONUS;
}

static stock JobSkill_Save(playerid, E_JOB:job)
{
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `job_skills` (`account_id`, `job`, `done`) VALUES (%d, %d, %d) ON DUPLICATE KEY UPDATE `done` = %d",
        g_Player[playerid][pDbId], _:job, g_JobDone[playerid][job], g_JobDone[playerid][job]);
    mysql_tquery(g_SQL, query);
}

// One more finished job; tells the player when it brings a new level.
stock JobSkill_Add(playerid, E_JOB:job)
{
    new before = JobSkill_Level(playerid, job);
    g_JobDone[playerid][job]++;
    JobSkill_Save(playerid, job);
    if (JobSkill_Level(playerid, job) > before)
    {
        Msg_Success(playerid, "Skill za posao %s je sada %d: +%d%% na platu.", g_JobInfo[job][jbName], JobSkill_Level(playerid, job), JobSkill_BonusPercent(playerid, job));
    }
}

stock JobSkill_Show(playerid, E_JOB:job)
{
    new level = JobSkill_Level(playerid, job);
    if (level >= JOB_SKILL_MAX)
    {
        Msg_Info(playerid, "Skill (%s): %d/%d, najvisi; %d %s, +%d%% na platu.", g_JobInfo[job][jbName], level, JOB_SKILL_MAX, g_JobDone[playerid][job], g_JobInfo[job][jbSkillUnit], JobSkill_BonusPercent(playerid, job));
        return;
    }
    Msg_Info(playerid, "Skill (%s): %d/%d; %d %s (sledeci nivo na %d), +%d%% na platu.", g_JobInfo[job][jbName], level, JOB_SKILL_MAX, g_JobDone[playerid][job], g_JobInfo[job][jbSkillUnit], g_JobSkillNeeded[level], JobSkill_BonusPercent(playerid, job));
}

static stock JobSkill_Set(playerid, targetid, E_JOB:job, level)
{
    g_JobDone[targetid][job] = g_JobSkillNeeded[level - 1];
    JobSkill_Save(targetid, job);
    new details[64];
    format(details, sizeof(details), "skill %s %d (%d %s)", g_JobInfo[job][jbName], level, g_JobDone[targetid][job], g_JobInfo[job][jbSkillUnit]);
    Staff_Log(playerid, "setskill", targetid, details);
    Msg_Admin(playerid, "%s: %s.", Account_Name(targetid), details);
    if (targetid != playerid)
    {
        Msg_Info(targetid, "Admin %s vam je postavio skill za posao %s na %d.", Account_Name(playerid), g_JobInfo[job][jbName], level);
    }
}

static stock bool:JobSkill_TargetStillHere(playerid)
{
    new targetid = g_JobSkillTarget[playerid];
    if (targetid == INVALID_PLAYER_ID || !Account_IsLoggedIn(targetid) || g_AccountRace[targetid] != g_JobSkillTargetRace[playerid])
    {
        Msg_Error(playerid, "Igrac vise nije na serveru.");
        return false;
    }
    return true;
}

static stock JobSkill_AskLevel(playerid)
{
    new text[128], targetid = g_JobSkillTarget[playerid], E_JOB:job = g_JobSkillJob[playerid];
    format(text, sizeof(text), "%s, posao %s: skill %d/%d.\n\nNovi skill (1-%d):", Account_Name(targetid), g_JobInfo[job][jbName],
        JobSkill_Level(targetid, job), JOB_SKILL_MAX, JOB_SKILL_MAX);
    ShowPlayerDialog(playerid, DIALOG_SKILL_LEVEL, DIALOG_STYLE_INPUT, "Skill", text, "Postavi", "Nazad");
}

static stock JobSkill_ShowJobs(playerid)
{
    new body[512], line[80], count, targetid = g_JobSkillTarget[playerid];
    strcopy(body, "Posao\tSkill\n");
    for (new E_JOB:job = JOB_NONE; job < E_JOB; job++)
    {
        if (!JobSkill_Has(job))
        {
            continue;
        }
        format(line, sizeof(line), "%s\t%d/%d (%d %s)\n", g_JobInfo[job][jbName], JobSkill_Level(targetid, job), JOB_SKILL_MAX, g_JobDone[targetid][job],
            g_JobInfo[job][jbSkillUnit]);
        strcat(body, line);
        g_JobSkillListed[playerid][E_JOB:count++] = job;
    }
    new title[48];
    format(title, sizeof(title), "Skill - %s", Account_Name(targetid));
    ShowPlayerDialog(playerid, DIALOG_SKILL_JOB, DIALOG_STYLE_TABLIST_HEADERS, title, body, "Izaberi", "Zatvori");
}

stock bool:JobSkill_OnDialogResponse(playerid, dialogid, response, listitem, const inputtext[])
{
    switch (dialogid)
    {
        case DIALOG_SKILL_JOB:
        {
            if (!response || !Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD) || !JobSkill_TargetStillHere(playerid) || listitem < 0 || listitem >= _:E_JOB)
            {
                return true;
            }
            new E_JOB:job = g_JobSkillListed[playerid][E_JOB:listitem];
            if (!JobSkill_Has(job))
            {
                return true;
            }
            g_JobSkillJob[playerid] = job;
            JobSkill_AskLevel(playerid);
        }
        case DIALOG_SKILL_LEVEL:
        {
            if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD) || !JobSkill_TargetStillHere(playerid))
            {
                return true;
            }
            if (!response)
            {
                JobSkill_ShowJobs(playerid);
                return true;
            }
            new level = strval(inputtext);
            if (level < 1 || level > JOB_SKILL_MAX)
            {
                Msg_Error(playerid, "Skill je od 1 do %d.", JOB_SKILL_MAX);
                JobSkill_AskLevel(playerid);
                return true;
            }
            JobSkill_Set(playerid, g_JobSkillTarget[playerid], g_JobSkillJob[playerid], level);
        }
        default:
        {
            return false;
        }
    }
    return true;
}

// The job is picked from a list of the jobs that have a skill, then the level is typed.
cmd:setskill(playerid, params[])
{
    if (!Staff_CheckAdmin(playerid, ADMIN_LEVEL_HEAD))
    {
        return 1;
    }
    new targetid;
    if (sscanf(params, "u", targetid))
    {
        Msg_Usage(playerid, "/setskill [id ili ime] (bira se posao, pa skill 1-%d)", JOB_SKILL_MAX);
        return 1;
    }
    if (targetid == INVALID_PLAYER_ID || !Account_IsLoggedIn(targetid))
    {
        Msg_Error(playerid, "Igrac nije na serveru.");
        return 1;
    }
    g_JobSkillTarget[playerid] = targetid;
    g_JobSkillTargetRace[playerid] = g_AccountRace[targetid];
    JobSkill_ShowJobs(playerid);
    return 1;
}
