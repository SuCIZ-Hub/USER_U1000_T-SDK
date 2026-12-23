using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Data.OleDb;
using System.Globalization;
using System.Security.Cryptography;
using System.Text;
using System.Web;

public sealed class Challenge
{
    public int RandomValue { get; set; }
    public int Key1 { get; set; }
    public int Key2 { get; set; }
    public int Key3 { get; set; }
    public int Key4 { get; set; }
    public string Username { get; set; }
    public DateTime CreatedUtc { get; set; }
}

public sealed class LimitOperationResult
{
    public string FunFlag { get; set; }
    public uint Time { get; set; }
    public uint Count { get; set; }
    public DateTime CreatedUtc { get; set; }
}

public static class AuthSupport
{
    // The local U1000 page returns with a cross-site POST.  Do not associate an
    // authentication transaction with ASP.NET_SessionId: the browser may not
    // send that cookie on the return request.  authId is an unpredictable,
    // single-use transaction identifier instead.
    private static readonly object TransactionLock = new object();
    private static readonly Dictionary<string, Challenge> Challenges =
        new Dictionary<string, Challenge>(StringComparer.Ordinal);
    private static readonly Dictionary<string, LimitOperationResult> LimitResults =
        new Dictionary<string, LimitOperationResult>(StringComparer.Ordinal);

    public static OleDbConnection OpenDatabase()
    {
        string path = HttpContext.Current.Server.MapPath("~/App_Data/key.mdb");
        var connection = new OleDbConnection(
            "Provider=Microsoft.ACE.OLEDB.12.0;Data Source=" + path + ";Persist Security Info=False;");
        connection.Open();
        return connection;
    }

    public static string NewToken()
    {
        byte[] bytes = new byte[32];
        using (var random = RandomNumberGenerator.Create()) random.GetBytes(bytes);
        return ToHex(bytes);
    }

    public static string NewAuthId()
    {
        byte[] bytes = new byte[16];
        using (var random = RandomNumberGenerator.Create()) random.GetBytes(bytes);
        return ToHex(bytes).ToLowerInvariant();
    }

    public static int NewRandomInt32()
    {
        byte[] bytes = new byte[4];
        using (var random = RandomNumberGenerator.Create()) random.GetBytes(bytes);
        return BitConverter.ToInt32(bytes, 0);
    }

    public static void StoreChallenge(string authId, Challenge challenge)
    {
        lock (TransactionLock)
        {
            RemoveExpiredTransactions();
            Challenges[authId] = challenge;
        }
    }

    // Consume once so that a response cannot be replayed.
    public static bool TryConsumeChallenge(string authId, out Challenge challenge)
    {
        challenge = null;
        if (String.IsNullOrWhiteSpace(authId)) return false;
        lock (TransactionLock)
        {
            RemoveExpiredTransactions();
            if (!Challenges.TryGetValue(authId, out challenge)) return false;
            Challenges.Remove(authId);
            return true;
        }
    }

    public static void StoreLimitResult(string resultId, string funFlag, uint time, uint count)
    {
        lock (TransactionLock)
        {
            RemoveExpiredTransactions();
            LimitResults[resultId] = new LimitOperationResult
            {
                FunFlag = funFlag, Time = time, Count = count, CreatedUtc = DateTime.UtcNow
            };
        }
    }

    public static bool TryConsumeLimitResult(string resultId, out LimitOperationResult result)
    {
        result = null;
        if (String.IsNullOrWhiteSpace(resultId)) return false;
        lock (TransactionLock)
        {
            RemoveExpiredTransactions();
            if (!LimitResults.TryGetValue(resultId, out result)) return false;
            LimitResults.Remove(resultId);
            return true;
        }
    }

    private static void RemoveExpiredTransactions()
    {
        int ttl = Int32.Parse(ConfigurationManager.AppSettings["ChallengeTtlSeconds"] ?? "300",
            CultureInfo.InvariantCulture);
        DateTime cutoff = DateTime.UtcNow.AddSeconds(-ttl);
        var expiredChallenges = new List<string>();
        foreach (var item in Challenges) if (item.Value.CreatedUtc < cutoff) expiredChallenges.Add(item.Key);
        foreach (string key in expiredChallenges) Challenges.Remove(key);
        var expiredResults = new List<string>();
        foreach (var item in LimitResults) if (item.Value.CreatedUtc < cutoff) expiredResults.Add(item.Key);
        foreach (string key in expiredResults) LimitResults.Remove(key);
    }

    public static bool FixedTimeEqualsHex(string expected, string actual)
    {
        if (expected == null || actual == null || expected.Length != actual.Length) return false;
        int difference = 0;
        for (int i = 0; i < expected.Length; i++) difference |= expected[i] ^ actual[i];
        return difference == 0;
    }

    public static string ToHex(byte[] bytes)
    {
        var result = new StringBuilder(bytes.Length * 2);
        foreach (byte value in bytes) result.Append(value.ToString("X2", CultureInfo.InvariantCulture));
        return result.ToString();
    }

    public static int ComputeLock32(Challenge c)
    {
        unchecked
        {
            uint rnd = (uint)c.RandomValue;
            int x1 = (int)(rnd & 0xffff), x2 = (int)(rnd >> 16);
            int y1 = ((x1 ^ c.Key2) + (x2 ^ c.Key1)) & 0xffff;
            if (y1 > 32767) y1 -= 32767;
            y1 = (y1 ^ 16) & 0xffff;
            if (y1 > 32767) y1 -= 32767;
            y1 = (y1 % c.Key4) & 0xffff;
            int y = y1 ^ c.Key3;
            if (y > 50000) y -= 50001;
            int y11 = (x1 + c.Key1) & 0xffff;
            if (y11 > 32767) y11 -= 32767;
            int y22 = (y11 % c.Key3) & 0xffff;
            y11 = c.Key4 ^ x2;
            int y2 = y22 ^ y11;
            if (y2 > 50000) y2 -= 50001;
            y ^= y2;
            return ((y2 & 0xffff) << 16) ^ y;
        }
    }

    public static void DisableCache(HttpResponse response)
    {
        response.Cache.SetCacheability(HttpCacheability.NoCache);
        response.Cache.SetNoStore(); response.Cache.SetExpires(DateTime.UtcNow.AddYears(-1));
    }

    // .NET 4.5 has no SameSite configuration property. The device returns through
    // a cross-site POST, so emit a compatible session cookie explicitly.
    public static void EnsureCrossSiteSessionCookie()
    {
        HttpContext context = HttpContext.Current;
        var manager = new System.Web.SessionState.SessionIDManager();
        string sessionId = manager.GetSessionID(context);
        if (!String.IsNullOrEmpty(sessionId))
        {
            context.Response.AppendHeader("Set-Cookie", "ASP.NET_SessionId=" + sessionId
                + "; path=/; HttpOnly; Secure; SameSite=None");
        }
    }
}
