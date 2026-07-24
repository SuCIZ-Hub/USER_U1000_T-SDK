
Public Class Class1
[DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern uint Lock32_Function(uint x, uint con);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern int Counter(string pass, uint con, uint mini, uint tag);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern int WriteLock(int address, int lockdata, string pass, uint con, uint mini);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern int SetLock(int functioncode, uint timelimit, string pass, string password, uint con, uint mini);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        unsafe public static extern int ReadSystemTime(byte* Ptime, string password, uint con, uint mini);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern void UnShieldLock();

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        unsafe public static extern int ReadLock(int lockaddress, long* data, String pass, uint con, uint mini);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern int WriteLockS(int LockAddr, string WriteString, string password, uint con, uint mini);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern int Read_Data(string password, uint con, uint mini);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern int Read_Time(string password, uint con, uint mini);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        unsafe public static extern int ReadLockS(byte* data, int addr, string password, uint con, uint mini);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern int Resettime(uint mini, string password, uint con);

        [DllImport("cdllt.dll", CharSet = CharSet.Ansi)]
        public static extern uint shieldPC(uint Rand, uint key1, uint key2, uint key3, uint key4);

End Class
